#include "simsearch.hpp"
#include "utils.hpp"
#include <algorithm>
#include <numeric>

SimSearch::SimSearch(const Matrix &data, const Matrix &clusters) : mat_data(data), mat_clusters(clusters) {} // Constructor

std::vector<size_t> SimSearch::search_without(const float *query, size_t top_k) {
    size_t n = mat_data.getN();      // number of data points
    size_t dim = mat_data.getDim();  // dimension of each data point
    std::vector<float> distances(n); // vector to store distances

    for (size_t i = 0; i < n; i++) {
        const float *row = mat_data.getRow(i);
        distances[i] = vec_compute_distance(query, row, dim);
    }
    std::vector<size_t> indices = argsort(distances);
    return std::vector<size_t>(indices.begin(), indices.begin() + top_k); // return top_k indices
}

std::vector<size_t> SimSearch::search_with_clusters(const float *query, size_t top_k){
    //falta nigga
    
    return std::vector<size_t>();
}