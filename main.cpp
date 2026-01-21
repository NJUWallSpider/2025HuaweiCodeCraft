#include <cstdio>
#include <cassert>
#include <cstdlib>
#include "delete.h"
#include "write.h"
#include "read_re.h"
#include "collect.h"
#include <fstream>
#include <algorithm>
// Debug
#include <chrono>

void timestamp_action(SharedData& data)
{
    int timestamp;
    scanf("%*s%d", &timestamp);
    printf("TIMESTAMP %d\n", timestamp);
    data.timestamp = timestamp;

    fflush(stdout);
}

void assign_read_labels(SharedData& data, int slicing) {
    data.readable_labels.clear();
    std::vector<int> read_amount(data.M, 0);
    for (int i = 0; i < data.M; i++) {
        read_amount[i] = data.fre_read[i][slicing];
    }
    std::vector<int> indices(data.M);
    // Initialize index array to 0, 1, 2, ...
    for (int i = 0; i < data.M; ++i) {
        indices[i] = i;
    }
    // Sort indices based on values in v (ascending)
    std::sort(indices.begin(), indices.end(), [&read_amount](int a, int b) {
        return read_amount[a] > read_amount[b];
    });
    std::sort(read_amount.begin(), read_amount.end(), std::greater<int>());
    int total_amount = 0;
    for (int i = 0; i < data.M; i++) {
        total_amount += read_amount[i];
        double debug = total_amount / (FrePerSlicing * 2.17);
        if (total_amount / (FrePerSlicing * 2.17) <= 100) {
            data.readable_labels.push_back(indices[i] + 1);
        } else {
            break;
        }
    }
}

int main(int argc, char* argv[])
{
    //freopen("data/sample_practice.in", "r", stdin); // Redirect stdin to input.txt file
     // Open input file
    SharedData& data = SharedData::instance();

    Deleter deleter(data);
    Writer writer(data);
    Reader reader(data);
    Collector collector(data);
    
    int count_slicing = 0;
    for (int t = 1; t <= data.T + ExtraTime; t++) {
        timestamp_action(data);

        // presolve region
        if (data.timestamp == count_slicing * FrePerSlicing + 1) {
            assign_read_labels(data, count_slicing);
            count_slicing++;
        }

        deleter.delete_action();
        writer.write_action();
        reader.read_request();
        reader.read_object();
        
        if (t % FrePerSlicing == 0) {
            collector.gc_action();
        }
        
    }
    fclose(stdin);
    return 0;
}