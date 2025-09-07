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
    // Matrix mat(2,2);
    // float x[] = {1,2};
    // mat.show();
    // vec_add(x, x, 2);
    // vec_divide(x, 3, 2);
    // mat.setRow(0, x);
    // mat.show();
    // return 0;
    std::string str_data("../../data_eda.npy");
    Matrix mat(str_data);

    Cluster clusters(mat, 128);
    clusters.applyClustering();
    SimSearch ss(mat, clusters);
    const float *query = mat.getRow(999);
    std::vector<size_t> inds_without = ss.search_without(query, 15);
    std::cout << "Indices of the 10 nearest neighbors withoput clustering: ";
    print_vector(inds_without);
    std::cout << "Comparison count: " << ss.getComparisonCount() << std::endl;
    std::cout << "Time without clustering (microseconds): " << ss.getTimeWithoutClustering() << std::endl;

    std::vector<size_t> inds_with = ss.search_with_clusters(query, 15);
    std::cout << "Indices of the 10 nearest neighbors with clustering: ";
    print_vector(inds_with);
    std::cout << "Comparison count: " << ss.getComparisonCount() << std::endl;
    std::cout << "Time with clustering (microseconds): " << ss.getTimeWithClustering() << std::endl;

    // const float *row = mat.getRow(999);
    
    // print_array(row, mat.getDim());
    // Cluster cluster(mat, 8);
    // cluster.applyClustering();    
    // std::cout << "--- print clusters" << std::endl;
    // cluster.print_clusters();
    // std::vector<size_t> inds_0= cluster.getInds(0);
    // std::vector<size_t> inds_1= cluster.getInds(1);
    // print_vector(inds_0);
    // print_vector(inds_1);
    
    
    return 0;
}