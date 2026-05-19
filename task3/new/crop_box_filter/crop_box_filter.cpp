#include "crop_box_filter.hpp"

#include <cstring>
#include <vector>
#include <cmath>

namespace pointcloud_preprocessor
{

CropBoxFilter::CropBoxFilter() : Filter("CropBoxFilter") {}

bool CropBoxFilter::IsPointInCropBox(double x, double y, double z) const noexcept
{
    return (x > crop_box_param_.min_x && x < crop_box_param_.max_x) &&
           (y > crop_box_param_.min_y && y < crop_box_param_.max_y) &&
           (z > crop_box_param_.min_z && z < crop_box_param_.max_z);
}
std::unique_ptr<PointCloud> CropBoxFilter::Apply(const PointCloud& pc)
{
  if (pc.GetSize() == 0) {
      return nullptr;
  }    
  const auto& pc_type = pc.GetPointCloudType();
  const size_t point_size = pc_type.GetPointSize();
  const size_t pc_size = pc.GetSize();

  std::vector<double> output;
  output.resize(pc_size * point_size);

  size_t output_size = 0;
  
  std::vector<double> point_buffer(point_size);
  for (size_t i = 0; i < pc_size; ++i) {
    pc.GetPoint(i, point_buffer);
    const double x = point_buffer[0];
    const double y = point_buffer[1];
    const double z = point_buffer[2];

    if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) {
      logger_->log("Ignoring point containing NaN values");
      continue;
    }

    bool is_point_inside = IsPointInCropBox(x, y, z);
    if ((!crop_box_param_.negative && is_point_inside) || (crop_box_param_.negative && !is_point_inside)) {
      memcpy(&output[output_size], point_buffer.data(), point_size * sizeof(double));
      output_size += point_size;
    }
  }

  output.resize(output_size);

  auto result = std::make_unique<PointCloud>();
  result->Init(pc_type, output);
  return result;
}

void CropBoxFilter::SetFilterParameters(const FilterParameters& param)
{

  CropBoxParam new_param{};

  new_param.min_x = param.GetParameter("min_x", new_param.min_x);
  new_param.max_x = param.GetParameter("max_x", new_param.max_x);
  new_param.min_y = param.GetParameter("min_y", new_param.min_y);
  new_param.max_y = param.GetParameter("max_y", new_param.max_y);
  new_param.min_z = param.GetParameter("min_z", new_param.min_z);
  new_param.max_z = param.GetParameter("max_z", new_param.max_z);
  new_param.negative = static_cast<bool>(param.GetParameter("negative", crop_box_param_.negative ? 1 : 0));

  //NOTE: The first check for zeros is not obvious: perhaps an inaccuracy needs to be corrected, or perhaps an implicit critical logic.
  if (
    new_param.min_x != 0 && new_param.max_x != 0 &&
    new_param.min_y != 0 && new_param.max_y != 0 &&
    new_param.min_z != 0 && new_param.max_z != 0) {
    if ( crop_box_param_ != new_param ) {
      logger_->log("[paramCallback] Setting the minimum point to: " +
        std::to_string(new_param.min_x) + " " + std::to_string(new_param.min_y) + " " + std::to_string(new_param.min_z));
      logger_->log("[paramCallback] Setting the maximum point to: " +
        std::to_string(new_param.max_x) + " " + std::to_string(new_param.max_y) + " " + std::to_string(new_param.max_z));
      logger_->log(std::string("[paramCallback] Setting the filter negative flag to: ") + (new_param.negative ? "true" : "false"));
      crop_box_param_ = std::move(new_param);
    }
  }
  Filter::SetFilterParameters(param);

}

}  // namespace pointcloud_preprocessor
