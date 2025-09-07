#ifndef _SIM_SEARCH_HPP
#define _SIM_SEARCH_HPP

#include <vector>
#include "matrix.hpp"
#include "cluster.hpp"

class SimSearch{
private:
    const Matrix &mat_data; // data to be processed
    const Cluster &mat_clusters; // centroids to be used
    mutable size_t comparison_count;
    mutable double time_without_clustering;
    mutable double time_with_clustering;

public:
    SimSearch(const Matrix &data, const Cluster &clusters);
    std::vector<size_t> search_with_clusters(const float *query, size_t top_k);
    std::vector<size_t> search_without(const float *query, size_t top_k);
    size_t getComparisonCount() const;
    void resetComparisonCount();
    double getTimeWithoutClustering() const;
    double getTimeWithClustering() const;
};

#endif 