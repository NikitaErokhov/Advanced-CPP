#ifndef POINTCLOUD_H_
#define POINTCLOUD_H_

#include <string>
#include <stdexcept>
#include <vector>
#include <cmath>
#include <cstring>
#include <optional>

namespace pointcloud_type
{

enum class TypeId { 
	UNKNOWN = 0, 
	XYZIR, 
	XYZIRDAT 
};

struct PointType {

    constexpr PointType() noexcept = default;
    constexpr explicit PointType(TypeId type_id) noexcept : type_id_(type_id) {}
    explicit PointType(std::string_view type_str) noexcept : type_id_(FromString(type_str)) {}

    constexpr size_t GetPointSize() const noexcept {
        switch (type_id_) {
            case TypeId::XYZIR :    return 5;
            case TypeId::XYZIRDAT : return 8;
            default:           	    return 0;
        }
    }

    constexpr std::string_view GetTypeName() const noexcept {
        switch (type_id_) {
            case TypeId::XYZIR :    return "XYZIR";
            case TypeId::XYZIRDAT : return "XYZIRDAT";
            default:           		return "UNKNOWN";
        }
    }
    constexpr TypeId GetType() const noexcept {
        return type_id_;
    }

    constexpr bool IsValid() const noexcept { return type_id_ != TypeId::UNKNOWN; }

private:
    TypeId type_id_ = TypeId::UNKNOWN;
	
    static constexpr TypeId FromString(std::string_view type_str) noexcept {
        if (type_str == "XYZIR")    return TypeId::XYZIR;
        if (type_str == "XYZIRDAT") return TypeId::XYZIRDAT;
        return TypeId::UNKNOWN;
    }
    };

}  // namespace pointcloud_type


// The lidar's pointcloud contains coordinates of point (X, Y and Z) and Intencity of ret beam for point (I) and beam ring (R)
// Also it can contains Distance (D), Azimuth (A) and Timestamp (T)

class PointCloud {
public:
	void Init(pointcloud_type::PointType pc_type, size_t points_count) {
        if (!pc_type.IsValid()) {
            throw std::invalid_argument("Unknown PointCloudType: " + std::string(pc_type.GetTypeName()));
        }
        if (pc_type.GetPointSize() == 0) {
            throw std::invalid_argument("Invalid PointCloudType: " + std::string(pc_type.GetTypeName()) + ". Point size must be positive. ");
        }
        pointcloud_type_ = pc_type;
        size_ = points_count;
		point_size_ = pointcloud_type_.GetPointSize();
        points_.resize(size_ * point_size_);
	}

    void Init(const std::string& type_str, size_t points_count) {
        Init(pointcloud_type::PointType{type_str}, points_count);
    }
    
    void Init(pointcloud_type::PointType pc_type, const std::vector<double>& data) {
        if (!pc_type.IsValid())
            throw std::invalid_argument("Unknown PointCloudType: " + std::string(pc_type.GetTypeName()));

        const size_t p_size = pc_type.GetPointSize();

        pointcloud_type_ = pc_type;
        point_size_ = p_size;

        if (data.empty()) {
            size_ = 0;
            points_.clear();
            return;
        }

        if (data.size() % p_size != 0)
            throw std::invalid_argument("Data size mismatch given type: expected multiple of " + std::to_string(p_size) + ", got " + std::to_string(data.size()));

        size_ = data.size() / p_size;
        points_.resize(data.size());
        std::memcpy(points_.data(), data.data(), data.size() * sizeof(double));
    }

    void Init(const std::string& type_str, const std::vector<double>& data) {
        Init(pointcloud_type::PointType{type_str}, data);
    }
	void AddPoint(std::vector<double> point, size_t ind) {
        if (ind >= size_)
            throw std::out_of_range("Point index " + std::to_string(ind) + " out of cloud size " + std::to_string(size_));

        if (point.size() != point_size_)
            throw std::invalid_argument("Point size mismatch: expected " + std::to_string(point_size_) + 
                                      ", got " + std::to_string(point.size()));
        std::memcpy(&points_[ind * point_size_], point.data(), point_size_ * sizeof(double));
	}

	std::vector<double> GetPoint(size_t index) const {
        if (index >= size_) 
			throw std::out_of_range("Point index out of bounds");

        std::vector<double> out(point_size_);
        std::memcpy(out.data(), &points_[index * point_size_], point_size_ * sizeof(double));
        return out;
	}

    void GetPoint(size_t index, std::vector<double>& output) const {
        if (index >= size_) throw std::out_of_range("Point index out of bounds");
        if (output.size() != point_size_) output.resize(point_size_);
        std::memcpy(output.data(), &points_[index * point_size_], point_size_ * sizeof(double));
    }

    pointcloud_type::PointType GetPointCloudType() const noexcept { return pointcloud_type_; }
    size_t GetSize() const noexcept { return size_; }
    size_t GetPointSize() const noexcept { return point_size_; }

	
	std::optional<double> GetDistance(size_t index) const{
        if (index >= size_) 
			throw std::out_of_range("Point index out of bounds");

		if (pointcloud_type_.GetType() == pointcloud_type::TypeId::XYZIR) {
			double x = points_[index * point_size_ + 0];
			double y = points_[index * point_size_ + 1];
			double z = points_[index * point_size_ + 2];
			return std::hypot(x, y, z);
		}
		else if (pointcloud_type_.GetType() == pointcloud_type::TypeId::XYZIRDAT) {
			return points_[index * point_size_ + 5];
		}
		return std::nullopt;
	}

	std::optional<double> GetAzimuth(size_t index) const{
        if (index >= size_) 
			throw std::out_of_range("Point index out of bounds");

		if (pointcloud_type_.GetType() == pointcloud_type::TypeId::XYZIR) {
			double x = points_[index * point_size_ + 0];
			double y = points_[index * point_size_ + 1];
			return std::atan2(y, x);
		}
		else if (pointcloud_type_.GetType() == pointcloud_type::TypeId::XYZIRDAT) {
			return points_[index * point_size_ + 6];
		}
		return std::nullopt;
	}
private:
    pointcloud_type::PointType pointcloud_type_;
    size_t size_ = 0;
	size_t point_size_ = 0;
    std::vector<double> points_;
};

#endif //POINTCLOUD_H_