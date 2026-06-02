#ifndef SUPER_GLUE_H_
#define SUPER_GLUE_H_

#include <string>
#include <memory>
#include <NvInfer.h>
#include <Core>
#include <NvOnnxParser.h>
#include <opencv2/opencv.hpp>

#include "buffers.h"
#include "read_config.h"
#include "buffer_common.h"
#include "common.h"

using tensorrt_common::TensorRTUniquePtr;

class SuperGlue {
public:
    explicit SuperGlue(const SuperGlueConfig &superglue_config);

    bool build();

    bool infer(const Eigen::Matrix<double, 259, Eigen::Dynamic> &feature0,
               const Eigen::Matrix<double, 259, Eigen::Dynamic> &featrue1,
               Eigen::VectorXi &indices0,
               Eigen::VectorXi &indices1,
               Eigen::VectorXd &mscores0,
               Eigen::VectorXd &mscores1);

    int matching_points(Eigen::Matrix<double, 259, Eigen::Dynamic> &features0, Eigen::Matrix<double, 259,
            Eigen::Dynamic> &features1, std::vector<cv::DMatch> &matches, bool outlier_rejection = false);

    Eigen::Matrix<double, 259, Eigen::Dynamic> normalize_keypoints(
            const Eigen::Matrix<double, 259, Eigen::Dynamic> &features, int width, int height);

    void save_engine();

    bool deserialize_engine();
    static void where_negative_one(const int *flag_data, const int *data, int size, std::vector<int> &indices);
    static void max_matrix(const float *data, int *indices, float *values, int h, int w, int dim);
    static void equal_gather(const int *indices0, const int *indices1, int *mutual, int size);
    static void where_exp(const int *flag_data, float *data, std::vector<double> &mscores0, int size);
    static void where_gather(const int *flag_data, int *indices, std::vector<double> &mscores0, std::vector<double> &mscores1,
                      int size);
    static void and_threshold(const int *mutual0, int *valid0, const std::vector<double> &mscores0, double threhold);
    static void and_gather(const int *mutual1, const int *valid0, const int *indices1, int *valid1, int size);
    
private:
    SuperGlueConfig superglue_config_;
    std::vector<int> indices0_;
    std::vector<int> indices1_;
    std::vector<double> mscores0_;
    std::vector<double> mscores1_;

    nvinfer1::Dims keypoints_0_dims_{};
    nvinfer1::Dims scores_0_dims_{};
    nvinfer1::Dims descriptors_0_dims_{};

    nvinfer1::Dims keypoints_1_dims_{};
    nvinfer1::Dims scores_1_dims_{};
    nvinfer1::Dims descriptors_1_dims_{};

    nvinfer1::Dims output_scores_dims_{};

    nvinfer1::ICudaEngine *engine_;
    nvinfer1::IExecutionContext *context_;

    bool construct_network(nvinfer1::IBuilder *builder,
                           nvinfer1::INetworkDefinition *network,
                           nvinfer1::IBuilderConfig *config,
                           nvonnxparser::IParser *parser) const;

    bool process_input(const tensorrt_buffer::BufferManager &buffers,
                       const Eigen::Matrix<double, 259, Eigen::Dynamic> &features0,
                       const Eigen::Matrix<double, 259, Eigen::Dynamic> &features1);

    bool process_output(const tensorrt_buffer::BufferManager &buffers,
                        Eigen::VectorXi &indices0,
                        Eigen::VectorXi &indices1,
                        Eigen::VectorXd &mscores0,
                        Eigen::VectorXd &mscores1);
	Logger1 logger;

};
typedef std::shared_ptr<SuperGlue> SuperGluePtr;

#endif //SUPER_GLUE_H_
