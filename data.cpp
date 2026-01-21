#include "data.h"
#include <iostream>
#include <limits>
#include <numeric>
#include<random>

// void SharedData::proportion() {
    
//     int num_slice = (T - 1) / FrePerSlicing + 1;

//     //////////////////
//     std::vector<int> block_size(num_slice, 0);
//     std::vector<int> sum_slices(num_slice, 0);
//     int sum = 0;
//     for (int t = 0; t < num_slice; t++){
//         int sum_slice = 0;
//         for(int m = 0; m < M; m++){
//             sum_slice += fre_read[m][t];
//         }
//         sum += sum_slice;
//         sum_slices[t] = sum_slice;
//     }
//     for(int t = 0; t < num_slice; t++){
//         block_size[t] = static_cast<int>(V * (static_cast<double>(sum_slices[t])/sum));
//     }

//     //normalize并对disk_partition[m][t]赋值
//     std::vector<double> slice_proportion (M , 0.0);
//     for (int m = 0; m < M ; m++) {
//         slice_proportion[m] = static_cast<double>(current_slice_read[m])/ sum;
//         disk_partition[m+1] = static_cast<int>(block_size[t] * slice_proportion[m]);
//     }
        
// }



SharedData::SharedData():
    request(MaxRequestNum),
    object(MaxObjectNum),
    readable_labels()
{
    std::cin >> T >> M >> N >> V >> G >> K;

    // Initialize data
    disk = std::vector<std::vector<int>>(N + 1, std::vector<int>(V + 1, 0));
    //disk_point = std::vector<int>(N + 1, 1);
    disk_point = std::vector<std::vector<int>>(N + 1, std::vector<int>(2, 1));
    fre_del = std::vector<std::vector<int>>(M, std::vector<int>((T - 1) / FrePerSlicing + 1, 0));
    fre_write = std::vector<std::vector<int>>(M, std::vector<int>((T - 1) / FrePerSlicing + 1, 0));
    fre_read = std::vector<std::vector<int>>(M, std::vector<int>((T - 1) / FrePerSlicing + 1, 0));
    disk_partition = std::vector<int>(M + 1, 1 ); //==1是因为磁盘unit索引从1开始
    tag_max_capacity = std::vector<int>(M + 1, 0);
    label_assignment.resize(M + 1);
    request_num = 0;

    vec = std::vector<int>(M + 1, rand());

    // Read pre-processed data
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < (T - 1) / FrePerSlicing + 1; j++) {
            std::cin >> fre_del.at(i).at(j);
        }
    }

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < (T - 1) / FrePerSlicing + 1; j++) {
            std::cin >> fre_write.at(i).at(j);
        }
    }

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < (T - 1) / FrePerSlicing + 1; j++) {
            std::cin >> fre_read.at(i).at(j);
        }
    }

    std::vector<std::vector<double>> correlationMatrix = Count_Correlation(fre_read);// Calculate correlation matrix
    std::vector<bool> paired(M + 1, false);
    
    int count = 1;
    int n = 1;
    label_assignment[count] = 1;
    paired[count] = true;
    while (count < M) {
        int next_m = n;
        double max_correlation = std::numeric_limits<double>::lowest();
        int next_n = -1;

        // 2. Select the unpaired variable next_n with the highest correlation to next_m
        for (int i = 1; i <= M; ++i) {
            if (!paired[i] && correlationMatrix[next_m][i] > max_correlation) {
                max_correlation = correlationMatrix[next_m][i];
                next_n = i;
            }
        }

        if (next_n == -1) break; // No more variables to pair

        paired[next_n] = true;
        label_assignment[++count] = next_n;
        n = next_n;
    }

    // Assign values to the disk partition array based on pre-processed data
    int total_capacity = 0;
    for (int m = 1; m <= M ; m++) {
        int tag_total_occupied = 0;
        for (int j = 0; j < (T - 1) / FrePerSlicing + 1; j++) {
            int diff = fre_write[m-1][j] - fre_del[m-1][j];
            if (diff > 0) tag_total_occupied += diff;
        }
        tag_max_capacity[m] = tag_total_occupied; //in one slice
        total_capacity += tag_max_capacity[m];
    }

    int available_space = static_cast<int>(V * (1 - buffer)); // Available disk space
    int allocated_space = 0;
    for (int m = 1; m <= M; m++) {
        int label = label_assignment[m];
        // int label = m;
        double ratio = static_cast<double>(tag_max_capacity[label]) / total_capacity;
        // Allocate disk space
        int space_for_tag = static_cast<int>(available_space * ratio);
        // Update disk_partition
        disk_partition[m] = allocated_space + space_for_tag;
       // Accumulate allocated space
        allocated_space += space_for_tag;
    }

    printf("OK\n");
    fflush(stdout);

}