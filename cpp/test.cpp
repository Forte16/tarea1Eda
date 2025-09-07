#include "utils.hpp"
#include "matrix.hpp"
#include "cluster.hpp"
#include "simsearch.hpp"



 void print_vector(const std::vector<size_t> &v){
    for (size_t i = 0; i < v.size() ; i++){
        std::cout<<v[i]<<",";
    }
    std::cout<<std::endl;
 }

int main(int args, char* vargs[]){
    std::string str_data("../../data_eda.npy");
    //std::string str_queries("../../queries_eda.npy");
    //Matrix queries(str_queries);
    Matrix mat(str_data);

    Cluster clusters(mat, 128);
    clusters.applyClustering();
    SimSearch ss(mat, clusters);
    //std::vector<size_t> m_values = {8, 16, 32, 64, 128};
    //size_t n_queries = queries.getN();

    const float *query = mat.getRow(999);
    std::vector<size_t> inds_without = ss.search_without(query, 8);
    std::cout << "Indices of the 10 nearest neighbors withoput clustering: ";
    print_vector(inds_without);
    std::cout << "Comparison count: " << ss.getComparisonCount() << std::endl;
    std::cout << "Time without clustering (microseconds): " << ss.getTimeWithoutClustering() << std::endl;

    std::vector<size_t> inds_with = ss.search_with_clusters(query, 8);
    std::cout << "Indices of the 10 nearest neighbors with clustering: ";
    print_vector(inds_with);
    std::cout << "Comparison count: " << ss.getComparisonCount() << std::endl;
    std::cout << "Time with clustering (microseconds): " << ss.getTimeWithClustering() << std::endl;

    float avg_dist_without = 0.0;
    for (size_t idx : inds_without) {
        avg_dist_without += vec_compute_distance(query, mat.getRow(idx), mat.getDim());
    }
    avg_dist_without /= inds_without.size();

    float avg_dist_with = 0.0;
    for (size_t idx : inds_with) {
        avg_dist_with += vec_compute_distance(query, mat.getRow(idx), mat.getDim());
    }
    avg_dist_with /= inds_with.size();
    double total_error = std::abs(avg_dist_with - avg_dist_without);
    std::cout << "Error in average distance: " << total_error << std::endl;
    
    
    return 0;
}