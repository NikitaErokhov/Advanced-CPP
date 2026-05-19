#ifndef POINTCLOUD_PREPROCESSOR__CROP_BOX_FILTER_HPP_
#define POINTCLOUD_PREPROCESSOR__CROP_BOX_FILTER_HPP_

#include "../filter.hpp"
#include "../PointCloud.h"

#include <vector>
#include <memory>

namespace pointcloud_preprocessor
{

class CropBoxFilter : public pointcloud_preprocessor::Filter {

private:
  struct CropBoxParam {
    double min_x{ 0.0 };
    double max_x{ 0.0 };
    double min_y{ 0.0 };
    double max_y{ 0.0 };
    double min_z{ 0.0 };
    double max_z{ 0.0 };
    bool negative{false};

    bool operator==(const CropBoxParam& rhs) const noexcept
    {
      return min_x == rhs.min_x && max_x == rhs.max_x &&
             min_y == rhs.min_y && max_y == rhs.max_y &&
             min_z == rhs.min_z && max_z == rhs.max_z &&
             negative == rhs.negative;
    }
    bool operator!=(const CropBoxParam& rhs) const noexcept
    {
      return !(*this == rhs);
    }
  } crop_box_param_;

protected:
  virtual bool IsPointInCropBox(double x, double y, double z) const noexcept;
public:
  CropBoxFilter();
  std::unique_ptr<PointCloud> Apply(const PointCloud& pc) override;
  void SetFilterParameters(const FilterParameters& params) override;
};

}  // namespace pointcloud_preprocessor

#endif  // POINTCLOUD_PREPROCESSOR__CROP_BOX_FILTER_HPP_
