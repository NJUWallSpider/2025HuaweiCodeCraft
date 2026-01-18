#include <cmath>
#include <algorithm>
#include "read_re.h"
#include <random>
#include <chrono>
#include <string>
#include <climits>
#include <utility>

void Reader::read_request()
{
    int n_read, request_id, object_id;
    std::cin >> n_read;
    for (int i = 1; i <= n_read; i++) {
        scanf("%d%d", &request_id, &object_id); // request_id 从 1 开始, 每次递增 1
        // 给 data_.request 赋值
        Request& request = data_.request.at(request_id);
        Object& object = data_.object.at(object_id);
        request.request_id = request_id;
        request.object_id = object_id;
        request.prev_id = data_.object.at(object_id).last_request_point;
        request.is_done = false;
        request.timestamp = data_.timestamp;
        object.last_request_point = request_id;
        object.request_ids.emplace_back(request_id);
        object.is_requested = true;
        data_.request_num++;
    }
}

// int Reader::pass1_or_read0(int distance, int current_phase){
//     int tokens_reading = 0;
//     for(int i = 0 ;i < distance ; i++){
//         tokens_reading += get_read_cost(i + current_phase);
//     } 
//     if(distance + 64 > tokens_reading){
//         return 0;
//     }
//     else{
//         return 1;
//     }
// }

int Reader::get_nearest_object(int disk_id ,int point_index ) {
    int disk_point = data_.disk_point[disk_id][point_index]; // 获取当前硬盘磁头的位置
    std::vector<int>& disk = data_.disk.at(disk_id); // 获取当前硬盘
    // 从当前磁头开始查找最近的请求对象
    int total_advance = 0;
    do {
        // 当前磁头位置是否有对象
        if (disk[disk_point] != 0) {
            int object_id = disk[disk_point]; // 获取当前对象 id
            Object& object = data_.object.at(object_id); // 获取当前对象
            int replica_id = get_replica_id(object_id, disk_id);

            // 如果当前对象有请求, 返回
            if (object.is_requested && !data_.request[object.last_request_point].is_done) {
                return object_id;
            } else {
                disk_point = point_advance(disk_point, object.size); // 磁头位置加size
                total_advance += object.size; // 累计移动的距离
            }
        } else {
            disk_point = point_advance(disk_point, 1);  // 磁头位置加size
            total_advance += 1; // 累计移动的距离
        }
    } while (total_advance <= data_.V); // 如果移动的距离小于磁盘大小, 继续查找
    // 如果没有找到请求对象, 返回0
    return 0;
}

int Reader::f(int object_id, double timepast) {
    Object& object = data_.object[object_id];
    int g = (object.size + 1) * 0.5;
    double total_score = 0;
    for (int id : object.request_ids) {
        Request& request = data_.request[id];
        if (request.is_done) continue;
        double time_val;
        double x = data_.timestamp - request.timestamp + timepast;
        if (x <= 10) {
            time_val = 1 - 0.005 * x;
        } else if (x > 10 && x <= 105) {
            time_val = 1.05 - 0.01 * x;
        } else {
            time_val = 0;
        }
        total_score += g * time_val;
    } 
    return total_score;
    //return g;
}


std::pair<int, int> Reader::findMaxScoreInterval(std::vector<int> &disk, int s, int disk_id, int point_index)
{
    std::vector<Segment> segments;
    int start = 1;
    
    // 分割非零区段并计算得分
    while (start <= data_.V) {
        while (start <= data_.V) {
            int object_id = disk[start];
            if (object_id == 0) {
                start++;
                continue;
            }
            Object& object = data_.object[object_id];
            if (has_requested_object(disk, object, disk_id, point_index)) break;
            start += object.size;
        }
        if (start > data_.V) break;
        int end = start;
        while (end <= data_.V) {
            int object_id = disk[end];
            if (object_id == 0) break;
            Object& object = data_.object[object_id];
            if (!has_requested_object(disk, object, disk_id, point_index)) break;
            end += object.size;
        }
        end--;
        
        // 计算当前区段的得分
        int current_score = 0;
        int obj_start = start;
        double timepast = 0;
        while (obj_start <= end) {
            int object_id = disk[obj_start];
            int obj_end = obj_start;
            while (obj_end <= end && disk[obj_end] == object_id) obj_end++;
            timepast += (obj_end - obj_start) / 20;
            current_score += f(object_id, timepast);
            obj_end--;
            obj_start = obj_end + 1;
        }
        segments.push_back({start, end, current_score});
        start = end + 1;
    }
    
    if (segments.empty()) return {0, 0};
    
    // 计算相邻区段之间的距离
    std::vector<int> distances;
    for (int i = 0; i < segments.size() - 1; i++) {
        int distance = segments[i + 1].start - segments[i].end - 1;
        distances.push_back(distance);
    }
    
    int max_score = INT_MIN;
    int result_start = -1, result_end = -1;
    int num_segments = segments.size();
    
    for (int i = 0; i < num_segments; i++) {
        int current_score = segments[i].score;
        int current_start = segments[i].start;
        int current_end = segments[i].end;
        
        // 更新当前区段得分
        if (current_score > max_score || (current_score == max_score && current_start < result_start)) {
            max_score = current_score;
            result_start = current_start;
            result_end = current_end;
        }
        
        // 尝试合并后续区段
        for (int j = i + 1; j < num_segments; j++) {
            if (distances[j - 1] > s) break; // 距离超过s，无法合并
            current_score += segments[j].score;
            current_end = segments[j].end;
            
            // 更新最大得分和起始下标
            if (current_score > max_score || (current_score == max_score && current_start < result_start)) {
                max_score = current_score;
                result_start = current_start;
                result_end = current_end;
            }
        }
    }

    for (int i = result_start; i <= result_end;) {
        int object_id = disk[i];
        if (object_id == 0) {
            i++;
            continue;
        }
        Object& object = data_.object[object_id];
        object.assigned_disk = disk_id;
        object.assigned_point_index = point_index;
        i += object.size;
    }
    
    return {result_start, result_end};
}

bool Reader::assign_object_helper(int disk_id, int point_index) {
    int object_id = get_nearest_object(disk_id,point_index);
    if (object_id == 0) return false;
    current_object[disk_id][point_index] = object_id;
    Object& object = data_.object.at(object_id);

    // 对该对象的请求进行重置
    finish_list[disk_id][point_index].clear();
    for (int r : object.request_ids) {
        if (data_.request.at(r).is_done) continue;
        finish_list[disk_id][point_index].push_back(r);
    }
    object.request_ids.clear();
    object.is_requested = false;
    object.assigned_disk = 0;
    object.assigned_point_index = -1;
    return true;
}

// 为当前磁盘分配请求对象
void Reader::assign_object(int disk_id,int point_index) {
    if (current_object[disk_id][point_index] != 0) return;
    assign_object_helper(disk_id,point_index);
}

void Reader::record_read_done(int disk_id, int& success_read, std::vector<int> &req_id , int point_index) {
    if (current_object[disk_id][point_index] == 0) return;
    int object_id = current_object[disk_id][point_index];
    Object& object = data_.object.at(object_id);
    if (current_phase[disk_id][point_index] == object.size) { 
        if (!object.is_delete) {
            for (int r : finish_list[disk_id][point_index]) {
                if(data_.request.at(r).is_done == false){
                    req_id.push_back(r);
                    data_.request.at(r).is_done = true;
                    success_read++;   
                }     
            }
        } 
        current_object[disk_id][point_index] = 0;
        current_phase[disk_id][point_index] = 0;
    }
}



void Reader::read_object() {
    int success_read = 0;
    std::vector<int> req_id;
    std::vector<std::vector<std::string>> output(data_.N + 1, std::vector<std::string>(2, ""));
    //////////////////////////////////////
    for(int i = 1; i <= data_.N; i++) {
        std::vector<int>& disk = data_.disk[i];
        std::vector<int> tokens_comsumed (2 , 0); // 本时间片积累消耗的 tokens

        for (int point_index = 0; point_index < 2; point_index++) {
            int disk_point = data_.disk_point[i][point_index]; // 当前硬盘磁头的位置
            if ((start[i][point_index] == 0 || disk_point > end[i][point_index]) ) {
                auto p = findMaxScoreInterval(disk, data_.G / 16, i, point_index);
                start[i][point_index] = p.first;
                end[i][point_index] = p.second;
                /////////////////////////////
                if (start[i][point_index] != 0) {
                    data_.disk_point[i][point_index] = start[i][point_index];
                    int distance = dist(disk_point, start[i][point_index]);
                    if (!assign_object_helper(i, point_index)) continue;
                    current_phase[i][point_index] = 0;
                    read_count[i][point_index] = 0;
                    if (distance > data_.G - get_read_cost(i , point_index)) {
                        output[i][point_index] += "j " + std::to_string(start[i][point_index]) + "\n";
                        continue; 
                    } else {
                        for (int j = 1; j <= distance; j++) {
                            output[i][point_index] += "p";
                        }
                        tokens_comsumed[point_index] += distance;
                    }
                }
            }
            ////////////为硬盘磁头选择读取对象///////////////////
            assign_object(i, point_index); 
            if (current_object[i][point_index] == 0) {
                // printf("#\n");
                output[i][point_index] += "#\n";
                continue;
            } 
            ///////////////////////////////////
            int object_id = current_object[i][point_index];
            Object& object = data_.object.at(object_id);
            
            int current_rep_id = get_replica_id(object_id, i); // 当前请求需要读取的对象副本 id
            int current_block_point = object.unit[current_rep_id][current_phase[i][point_index] + 1]; // 当前需要读取的对象块在磁盘中的位置
            

            if (dist(disk_point, current_block_point) > data_.G && tokens_comsumed[point_index] == 0) { // 判断是否需要 jump
                output[i][point_index] += "j " + std::to_string(current_block_point) + "\n";
                // std::cout << "j " << current_block_point << std::endl;
                data_.disk_point[i][point_index] = current_block_point;
                read_count[i][point_index] = 0;
                continue;
            }

            bool can_read = true; // 标记是否可以读取
            
            while (current_object[i][point_index] > 0) { // 如果没有jump, 就一直移动或读取直到 tokens 用完
                object_id = current_object[i][point_index];
                Object& object = data_.object.at(object_id);
                disk_point = data_.disk_point[i][point_index]; 
                current_rep_id = get_replica_id(object_id, i);
                current_block_point = object.unit[current_rep_id][current_phase[i][point_index] + 1]; 
                int read_cost = get_read_cost(i, point_index); // 如果选择读取, 会消耗多少 tokens
                int count = 0 ; 
                if((  (dist(disk_point, current_block_point) <= 8 && read_count[i][point_index] >= 2) || (disk_point == current_block_point)) && can_read){ 
                    if (tokens_comsumed[point_index] + read_cost > data_.G) { // tokens 不够, 不能读取, 之后只能移动
                        can_read = false;
                        continue;
                    }
                    output[i][point_index] += "r"; 
                    disk_point_advance(i, 1, point_index); // 硬盘磁头位置加 1

                    if(disk_point == current_block_point) {current_phase[i][point_index]++; }// 对象的读取次数加 1
                    
                    read_count[i][point_index]++; // 本次连续读取的次数加 1
                    tokens_comsumed[point_index] += read_cost; 

                    // 一个时间片内一个硬盘可以读取多个对象
                    if (current_phase[i][point_index] == data_.object.at(object_id).size) {
                        record_read_done(i, success_read, req_id , point_index);
                        assign_object(i , point_index); 
                    }
                    if (tokens_comsumed[point_index] == data_.G) break; // 处理一种特殊情况

                } else { // 如果不同,则需要跳转
                    int distance = dist(disk_point, current_block_point);
                    if (!can_read || distance == 0) break;
                    if (distance + tokens_comsumed[point_index] > data_.G ) { // 如果移动到下一个对象块位置 tokens 不够
                        for (int j = 1; j <= data_.G - tokens_comsumed[point_index] - 1; j++) {
                            output[i][point_index] += "p";
                            // std::cout << "p";
                            disk_point_advance(i, 1,point_index);
                        }
                        read_count[i][point_index] = 0;
                        break;
                    } else {
                        for (int j = 1; j <= distance; j++) {
                            output[i][point_index] += "p";
                            // std::cout << "p";
                            disk_point_advance(i, 1,point_index);
                        }
                        tokens_comsumed[point_index] += distance;
                        read_count[i][point_index] = 0;
                    }
                }
            }
            output[i][point_index] += "#\n";
            // std::cout << "#" << std::endl; 
            }
    }
    ///////////////print////////////////
    for (int i = 1; i <= data_.N; i++) {
        for(int j=0; j < output[i].size(); j++){
            std::cout << output[i][j];
        }
    }
    std::cout << success_read << std::endl;
    for (int r : req_id) {
        std::cout << r << std::endl;
    }
    ///////////////拒绝请求///////////////
    refuse_request();
    /////////////////////////
    fflush(stdout);
}