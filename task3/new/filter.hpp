#ifndef POINTCLOUD_PREPROCESSOR__FILTER_HPP_
#define POINTCLOUD_PREPROCESSOR__FILTER_HPP_

#include "Logger.h"
#include "PointCloud.h"

#include <string>
#include <unordered_map>
#include <memory>

namespace pointcloud_preprocessor
{

class FilterParameters {
public:
    FilterParameters() = default;
    explicit FilterParameters(std::unordered_map<std::string, double> params) : params_(std::move(params)) {}
    
    // Add new parameter or change exsistent
    void ChangeParameter(const std::string& param_name, double param_val) {
        params_[param_name] = param_val;
    }

    double GetParameter(const std::string& param_name) const {
        return params_.at(param_name);
    }

    double GetParameter(const std::string& param_name, double default_val) const noexcept {
        auto it = params_.find(param_name);
        if (it == params_.end())
            return default_val;

        return it->second;
    }
private:
    std::unordered_map<std::string, double> params_;
};

/** \brief @b Filter represents the base filter class. 
 */
class Filter
{
public:
  explicit Filter(
    const std::string & filter_name = "pointcloud_preprocessor_filter") 
        : filter_name_(filter_name), 
          logger_(std::make_unique<Logger>(filter_name_)),
          params_(std::make_shared<FilterParameters>()) {}
  
  const std::string& GetFilterName() const noexcept { return filter_name_; }
  virtual ~Filter() = default;
  virtual std::unique_ptr<PointCloud> Apply(const PointCloud& pc) = 0;
  
  virtual void SetFilterParameters(const FilterParameters& params) {
        if (params_) {
            *params_ = params;
        }
  }

  const std::shared_ptr<const FilterParameters> GetFilterParameters() const noexcept{
        return params_;
  }
protected:
    std::string filter_name_ = "pointcloud_preprocessor_filter";
    std::unique_ptr<Logger> logger_;
    std::shared_ptr<FilterParameters> params_;
};

}  // namespace pointcloud_preprocessor

#endif  // POINTCLOUD_PREPROCESSOR__FILTER_HPP_
