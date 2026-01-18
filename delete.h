#ifndef SRC_DELETE_H
#define SRC_DELETE_H
#include <vector>
#include <cstdio>
#include <cassert>
#include <cstdlib>
#include "data.h"

class Deleter {
    SharedData& data_;
public:
    Deleter(SharedData& data) : data_(data) {}
    void do_object_delete(std::vector<int>& object_unit, std::vector<int>& disk_unit, int size);
    void delete_action();
};

#endif //SRC_DELETE_H