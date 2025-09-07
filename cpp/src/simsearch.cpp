#include "simsearch.hpp"
#include "utils.hpp"
#include <algorithm>
#include <numeric>
#include <iostream>
#include <chrono>

using namespace std::chrono;

SimSearch::SimSearch(const Matrix &data, const Cluster &clusters) : mat_data(data), mat_clusters(clusters), comparison_count(0),
                    time_without_clustering(0), time_with_clustering(0) {} // Constructor

std::vector<size_t> SimSearch::search_without(const float *query, size_t top_k) {
    resetComparisonCount();
    size_t n = mat_data.getN();      // number of data points
    size_t dim = mat_data.getDim();  // dimension of each data point
    std::vector<float> distances(n); // vector to store distances

    auto start = high_resolution_clock::now();
    for (size_t i = 0; i < n; i++) {
        const float *row = mat_data.getRow(i);
        distances[i] = vec_compute_distance(query, row, dim);
        comparison_count++;
    }
    std::vector<size_t> indices = argsort(distances);
    auto end_distances = high_resolution_clock::now();
    time_without_clustering = duration_cast<microseconds>(end_distances - start).count();
    return std::vector<size_t>(indices.begin(), indices.begin() + top_k); // return top_k indices
}

std::vector<size_t> SimSearch::search_with_clusters(const float *query, size_t top_k){
    resetComparisonCount();
    size_t k = mat_clusters.getK();
    size_t dim = mat_data.getDim();
    Matrix centroids = mat_clusters.getCentroids();
    std::vector<float> centroid_distances(k);
    if (k == 0) {
        return search_without(query, top_k); // Fallback to search without clustering
    }

    auto start = high_resolution_clock::now();
    for (size_t i = 0; i < k; i++) {
        const float* centroid = centroids.getRow(i);
        centroid_distances[i] = vec_compute_distance(query, centroid, dim);
        comparison_count++;
    }
    std::vector<size_t> cluster_order = argsort(centroid_distances);
    std::vector<size_t> candidates_indices;
    const std::vector<size_t>* all_ids = mat_clusters.getAllInds();
    for (size_t i = 0; i < k; i++){
        size_t cluster_id = cluster_order[i];
        const std::vector<size_t> &indices_in_cluster = all_ids[cluster_id];
        candidates_indices.insert(candidates_indices.end(), indices_in_cluster.begin(), indices_in_cluster.end());
        if (candidates_indices.size() >= top_k * 2){
            break;
        }
    }
    std::vector<float> candidate_distances(candidates_indices.size());
    for (size_t i = 0; i < candidates_indices.size(); i++){
        const float *row = mat_data.getRow(candidates_indices[i]);
        candidate_distances[i] = vec_compute_distance(query, row, dim);
        comparison_count++;
    }
    std::vector<size_t> sorted_candidates_indices = argsort(candidate_distances);
    auto end_centroid_sort = high_resolution_clock::now();

    time_with_clustering = duration_cast<microseconds>(end_centroid_sort - start).count();
    std::vector<size_t> result;
    for (size_t i = 0; i < std::min(top_k, sorted_candidates_indices.size()); i++){
        result.push_back(candidates_indices[sorted_candidates_indices[i]]);
    }
    
    return result;
}

size_t SimSearch::getComparisonCount() const {
    return comparison_count;
}

void SimSearch::resetComparisonCount() {
    comparison_count = 0;
}

double SimSearch::getTimeWithoutClustering() const {
    return time_without_clustering;
}

double SimSearch::getTimeWithClustering() const {
    return time_with_clustering;
}