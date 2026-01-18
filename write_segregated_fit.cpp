#include "write.h"
#include <algorithm>
#include <random>
/////////“大小分离分配”（Segregated Fit）

////存储策略：将把硬盘上较大的连续空间分配给较大的对象，把碎片化的空间分配给小的对象

void Writer::do_segregated_fit(std::vector<int> &object_unit, std::vector<int> &disk_unit, int size, int object_id, int lower_bound, int upper_bound, int* current_write_point) {
    // 1. 扫描硬盘上的空闲空间
    std::vector<std::pair<int, int>> free_blocks; // {起始位置, 连续空闲块长度}
    int start = -1, length = 0;
    
    if(lower_bound > upper_bound){
        std::swap(lower_bound, upper_bound);
    }
    for (int i = lower_bound; i <= upper_bound; i++) {
        if (disk_unit[i] == 0) { // 空闲块
            if (start == -1) start = i;
            length++;
        } else { // 非空闲块
            if (length > 0) {
                free_blocks.emplace_back(start, length);
            }
            start = -1;
            length = 0;
        }
    }
    if (length > 0) { // 处理最后一段空闲块
        free_blocks.emplace_back(start, length);
    }

    // 2. 按连续空闲块长度从小到大排序
    std::sort(free_blocks.begin(), free_blocks.end(), [](const std::pair<int, int> &a, const std::pair<int, int> &b) {
        return a.second < b.second;
    });


   ///////////////// 3. 分配空间写入////////////////////
    
    for (auto &block : free_blocks) {// block: {起始位置, 连续空闲块长度}
        int block_start = block.first;
        int block_length = block.second;
        int previous_write_point = *current_write_point;
        
        if(block_length >= size){
            for(int p = 0; p < size; p++){
                disk_unit[block_start + p] = object_id;
                object_unit[++*current_write_point] = block_start + p;
            }
            break;
        }
    }
}

   



