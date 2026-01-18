#include <cmath>
#include <algorithm>
#include "collect.h"
#include <random>
#include <chrono>
#include <string>
#include <climits>
#include <utility>
#define NUM 2

void Collector::update_object_info(int  object_id, int disk_id, int pre_unit,int cur_unit) {
    if (object_id == 0) return; // 如果对象为空，直接返回

    Object& obj = data_.object[object_id];
    for (int r = 0; r < RepNum; ++r) {
        if (obj.replica[r] == disk_id) {
            for(int i = 1 ;i <= obj.size ; i++){
                if(obj.unit[r][i] == pre_unit) { // 查找到更新的对象块
                    obj.unit[r][i] = cur_unit; // 更新对象块在磁盘中的位置
                    break;
                }    
        }
    }
}
}

std::pair<int,int> Collector::get_partition_index(int tag){
    ////////获取分区标签///////
    int index;
    for (index = 1; index <= data_.M; index++) {
        if (data_.label_assignment[index] == tag) break;
    }
    /////分区范围//////
    int a = data_.disk_partition[(index -1 + data_.M) % data_.M];
    int b = data_.disk_partition[(index + data_.M) % data_.M];

    return {a, b};
}
void Collector::gc_action()
{
    ///////////////////////////
    scanf("%*s %*s");
    printf("GARBAGE COLLECTION\n");
      ///////////////////////
    ///////////初始化每个磁盘的交换操作记录
    std::vector<std::vector<std::pair<int, int>>> swap_operations(data_.N + 1);


    ///////计算当前切片标签读取数量//////
    std::vector<std::pair<int, int>> label_read_counts; // {读取数量, 标签索引}
    for (int i = 0; i < data_.M; ++i) {
        label_read_counts.emplace_back(data_.fre_read[i][data_.timestamp / FrePerSlicing], i + 1);
    }
    ////////按读取数量降序排序////////
    std::sort(label_read_counts.rbegin(), label_read_counts.rend());
    
    /////////选择最多的NUM个标签////////
    std::vector<int> target_labels;
    for(int i = 0; i < NUM ; i++){
        target_labels.push_back(label_read_counts[i].second);
    }

    bool flag = true;
    /////////遍历每个硬盘的磁盘分区进行交换//////////
    for(int i = 0; i < data_.N; i++ ){
        int num_swap = 0; // 当前硬盘的替换次数
        for (int label : target_labels) {
            std::pair<int, int> partition_index = get_partition_index(label);
            int a = partition_index.first;
            int b = partition_index.second;
            for (int point = a; point <= b;) {
                int object_id = data_.disk[i][point];
                if (object_id == 0) {
                    point++; // 空单元跳过
                    continue; 
                }
                Object& obj = data_.object[object_id];
                // 如果不属于目标标签组，想办法换走
                if (obj.tag != label) {
                    // 优先从 obj.tag 中找目标标签组的对象
                    auto [obj_a, obj_b] = get_partition_index(obj.tag);
                    for (int j = obj_a; j <= obj_b; j++) {
                        int swap_object_id = data_.disk[i][j];
                        if (swap_object_id == 0) continue; // 空单元跳过
                        Object& swap_obj = data_.object[swap_object_id];
                        // 如果 swap_obj.tag 属于目标标签组且size相同，进行交换
                        if (swap_obj.tag == label && obj.size == swap_obj.size) {
                            // 交换操作
                            int rep_id = get_replica_id(object_id, i);
                            int swap_rep_id = get_replica_id(swap_object_id, i);
                            std::swap(data_.disk[i][point], data_.disk[i][j]);
                            for (int u = 1; u <= obj.size; u++) {
                                int& x = data_.object[object_id].unit[rep_id][u];
                                int& y = data_.object[swap_object_id].unit[swap_rep_id][u];
                                std::swap(x, y);
                                std::swap(data_.disk[i][x], data_.disk[i][y]); // 更新磁盘上的位置
                                swap_operations[i].emplace_back(x, y); // 记录交换操作
                                num_swap++;
                                if (num_swap == data_.K) {
                                    flag = false; // 达到交换次数限制
                                    break;
                                }
                            }
                           
                            // update_object_info(object_id, i, point, j);
                            // update_object_info(swap_object_id, i, j, point);
                        }
                        if (!flag) break; // 达到交换次数限制
                    }
                }
                point += obj.size; // 跳过已交换的对象
            }
        }
    }
    //////////////////////////////////
    // for (int i = 1; i <= data_.N; i++) {
    //     printf("0\n");
    // }
    for (int i = 0; i < data_.N; i++) {
        printf("%d\n", (int)swap_operations[i].size()); // 输出当前盘的交换操作次数
        for (const auto& op : swap_operations[i]) {
            printf("%d %d\n", op.first, op.second); // 输出交换操作的存储单元编号
        }
    }
    fflush(stdout);
}


