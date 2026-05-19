#ifndef POINTCLOUD__TESTS_
#define POINTCLOUD__TESTS_
#include "PointCloud.h"

#include <vector>
#include <string>

// For tests
inline void FillPointCloud(PointCloud* pc, size_t points_count, const pointcloud_type::PointType& point_type, const std::vector<double>& data) {
	size_t point_size = point_type.GetPointSize();
	pc->Init(point_type, points_count);
	size_t ind = 0;
	
	for (size_t i = 0; i < data.size(); i += point_size) {
		pc->AddPoint(std::vector<double>{data.begin() + point_size * ind, data.begin() + point_size * (ind + 1)}, ind);
		ind++;
	}
}
inline void FillPointCloud(PointCloud* pc, size_t points_count, const std::string& point_type, const std::vector<double>& data) {
	FillPointCloud(pc, points_count, pointcloud_type::PointType{point_type}, data);
}

#endif // POINTCLOUD__TESTS_