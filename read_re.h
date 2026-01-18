#ifndef SRC_READ_RE_H
#define SRC_READ_RE_H

#include <vector>
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <algorithm>
#include <tuple>
#include "data.h"

struct State {
    int g; // 剩余令牌
    int s; // 上一次操作状态
    
    bool operator==(const State& other) const {
        return g == other.g && s == other.s;
    }
};

namespace std {
    template<> struct hash<State> {
        size_t operator()(const State& k) const {
            return hash<int>()(k.g) ^ (hash<int>()(k.s) << 1);
        }
    };
}

struct Segment {
    int start;
    int end;
    int score;
};


// 重构: 基于对象而不是请求的读取策略
class Reader {

    SharedData& data_;
    std::vector<std::vector<int>> current_object; // 各个硬盘当前的要读取的对象
    std::vector<std::vector<int>> current_phase; // 各个硬盘当前的请求被读取的次数
    std::vector<std::vector<int>> read_count; // 本此连续读取的次数
    std::vector<std::vector<std::vector<int>>> finish_list; // 读取完当前对象可以完成的请求
    std::vector<std::string> action;
    
    inline int dist(int disk_point, int block) { // 计算硬盘磁头和block之间的距离
        if (disk_point <= block) return block - disk_point;
        else return data_.V - disk_point + block;
    }
    
    inline int get_read_cost(int disk_id,int point_index) { 
        switch (read_count[disk_id][point_index])
        {
        case 0:
            return 64;
        case 1:
            return 52;
        case 2:
            return 42;
        case 3:
            return 34;
        case 4:
            return 28;
        case 5:
            return 23;
        case 6:
            return 19;
        default:
            return 16;
        }
    }

    inline void disk_point_advance(int disk_id, int step ,int point_index) {
        data_.disk_point[disk_id][point_index] = (data_.disk_point[disk_id][point_index] + step - 1) % data_.V + 1;
    }

    inline int point_advance(int point, int step) {
        return (point + step - 1) % data_.V + 1;
    }
    
    inline int get_replica_id(int object_id, int disk_id) {
        for (int i = 1; i <= RepNum; i++) 
            if (data_.object.at(object_id).replica[i] == disk_id) 
                return i;
        return 0;
    }
    
    
    // 根据磁头位置返回下一个要读取的对象
    int get_nearest_object(int disk_id,int point_index);
    // 为当前磁盘分配请求对象
    //void assign_best_path(int disk_id, int s_initial);
    void assign_object(int disk_id, int point_index);
    // 记录对象读取完成
    void record_read_done(int disk_id, int& success_read, std::vector<int>& req_id ,int point_index);

    int f(int x, double timepast); // 得分函数

    std::pair<int, int> findMaxScoreInterval(std::vector<int> &disk, int s, int disk_id, int point_index);

    bool has_requested_object(std::vector<int>& disk, Object& object, int disk_id, int point_index) {
        if (!object.is_requested || object.is_delete || data_.request[object.last_request_point].is_done) return false;
        // Request& last_request = data_.request.at(object.last_request_point);
        //if (last_request.timestamp <= data_.timestamp - 105) return false;
        if ((object.assigned_disk != 0 && object.assigned_disk != disk_id) ||
            (object.assigned_disk == disk_id && object.assigned_point_index != point_index && object.assigned_point_index != -1)) {
            // return (rand() / static_cast<double>(RAND_MAX)) > 1;
            //return true;
            return false;
        }

        return true;
    }
    //int pass1_or_read0(int distance, int current_phase);

    std::vector<std::vector<int>> start, end;

    bool assign_object_helper(int disk_id,int point_index);

    void refuse_request();

    std::vector<int> read_time;
public:
    Reader(SharedData& data) : 
        data_(data), 
        current_object(data.N + 1, std::vector<int>(2 , 0)),
        current_phase(data.N + 1, std::vector<int>(2 , 0)),
        read_count(data.N + 1, std::vector<int>(2 , 0)),
        finish_list(data.N + 1 , std::vector<std::vector<int>>(2)),
        action(data.N + 1, ""),
        start(data.N + 1, std::vector<int>(2 , 0)),
        end(data.N + 1, std::vector<int>(2 , 0)),
        read_time(data_.N + 1, 105) {}
    void read_request();
    void read_object();
    // void read_a_round(std::vector<std::vector<std::string>>& output, int point_index , int* success_read, std::vector<int>& req_id);
};

#endif //SRC_READ_RE_H