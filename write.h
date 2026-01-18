#ifndef SRC_WRITE_H
#define SRC_WRITE_H
#include <vector>
#include <cstdio>
#include <cassert>
#include <cstdlib>
#include "data.h"
#include <random>

class Writer {
    SharedData& data_;
public:
    Writer(SharedData& data) : data_(data) {}
    void do_object_write(std::vector<int>& object_unit, std::vector<int>& disk_unit, int size, int tag, int object_id);
    void write_action();
    bool is_disk_space_sufficient(const std::vector<int> &disk_unit, int size);
    void do_segregated_fit(std::vector<int> &object_unit, std::vector<int> &disk_unit, int size, int object_id,int lower_bound,int upper_bound, int* current_write_point);
    int change_disk=false;
    int change_count = 0;
    
};

#endif //SRC_WRITE_H