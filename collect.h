
#include <vector>
#include <cstdio>
#include <cassert>
#include <cstdlib>
#include "data.h"

class Collector {
    SharedData& data_;
    inline int get_replica_id(int object_id, int disk_id) {
        for (int i = 1; i <= RepNum; i++) 
            if (data_.object.at(object_id).replica[i] == disk_id) 
                return i;
        return 0;
    }
public:
    Collector(SharedData& data) : data_(data) {}
    // void do_object_delete(std::vector<int>& object_unit, std::vector<int>& disk_unit, int size);
    // void delete_action();
    void gc_action();
    std::pair<int,int> get_partition_index(int tag);
    void update_object_info(int  object_id, int disk_id, int pre_unit,int cur_unit);
};
