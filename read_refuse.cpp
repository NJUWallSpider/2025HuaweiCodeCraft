#include <cmath>
#include <algorithm>
#include "read_re.h"
#include <random>
#include <chrono>
#include <string>
#include <climits>
#include <utility>

// 拒绝策略：从当前磁头计算，在规定时间内无法完成的请求直接拒绝
void Reader::refuse_request(){
    std::vector<int> refuse_id;
    int refuse_count = 0;
    const int LIMIT = 105;
    //估计读取完当前区间还需要多少个时间片
    // for (int i = 1; i <= data_.N; i++) {
    //     if (read_time[i] > 0) {
    //         read_time[i]--;
    //         continue;
    //     }
    //     std::vector<int> time(2, 0);
    //     for (int point_index = 0; point_index <= 1; point_index++) {
    //         int disk_point = data_.disk_point[i][point_index];
    //         int end_pos = end[i][point_index];
    //         time[point_index] = (end_pos - disk_point) * 16 / data_.G;
    //     }
    //     read_time[i] = std::min(time[0], time[1]);

    //     // 遍历该磁盘所有对象，提前 read_time[i] 个时间片拒绝不在当前区间的请求
    //     std::vector<int>& disk = data_.disk[i];
    //     int total_advance = 1;
    //     do {
    //         // 当前磁头位置是否有对象
    //         if (disk[total_advance] != 0) {
    //             int object_id = disk[total_advance]; // 获取当前对象 id
    //             Object& object = data_.object.at(object_id); // 获取当前对象
    //             // 如果当前对象不在区间内，提前拒绝
    //             if (!object.is_requested || (total_advance <= end[i][0] && total_advance >= start[i][0]) 
    //                 || (total_advance <= end[i][1] && total_advance >= start[i][1])) {
    //                 total_advance += object.size; // 累计移动的距离
    //                 continue;
    //             }
    //             for (auto it = --object.request_ids.end(); it != object.request_ids.begin(); --it) {
    //                 Request& request = data_.request.at(*it);
    //                 if (request.is_done) break;
    //                 if(data_.timestamp - request.timestamp > LIMIT) break;
    //                 if (data_.timestamp - request.timestamp + read_time[i] > LIMIT) {
    //                     refuse_count++;
    //                     refuse_id.push_back(request.request_id);
    //                     request.is_done = true;
    //                 }
    //             }
    //             total_advance += object.size; // 累计移动的距离
    //         } else {
    //             total_advance += 1; // 累计移动的距离
    //         }
    //     } while (total_advance <= data_.V); // 如果移动的距离小于磁盘大小, 继续查找
    // }

    //////保证不能完成的请求全部上报拒绝/////
    
    // 对 refuse_index 进行初始化
    if(data_.timestamp == LIMIT) {
        for(int i = data_.request_num; i >= 1; i--) {
            Request& request = data_.request.at(i);
            if(data_.timestamp - request.timestamp == LIMIT) {
                data_.refuse_index = i;
                break;
            }
        }
    }
    if(data_.timestamp >= LIMIT) {
        for(int i = data_.refuse_index; i >= 1; i--) {
            Request& request = data_.request.at(i);
            if(data_.timestamp - request.timestamp > LIMIT) {
                break;
            }
            if(!request.is_done && data_.timestamp - request.timestamp == LIMIT) {
                refuse_count++;
                refuse_id.push_back(request.request_id);
                request.is_done = true;
            }
        }
        for(int i = data_.refuse_index + 1; i <= data_.request_num; i++) {
            Request& request = data_.request.at(i);
            if(data_.timestamp - request.timestamp + 1 == LIMIT) {
                data_.refuse_index = i;
            } else {
                break;
            }
        }
    }
    std::cout << refuse_count << std::endl;
    for (int r : refuse_id) {
        std::cout << r << std::endl;
    }
}