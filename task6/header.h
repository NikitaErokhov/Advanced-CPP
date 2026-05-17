#include <string>
#include <iostream>
#include <exception>
#include <stdexcept>
#include <memory>
#include <vector>

enum class ControlPointType
{
    OPTIONAL=0,
    NECESSARY
};

class ControlPoint
{
private:
    std::string name_;
    std::pair<double, double> coords_;
    ControlPointType type_;
    double fine_;
public:

    ControlPoint(const std::string& name, const std::pair<double, double>& coords, ControlPointType type, double fine) 
    : name_(name), type_(type), fine_(0.0), coords_(0.0, 0.0)
    {
        if ( !(coords.first >= -90. && coords.first <= 90.) )
            throw std::invalid_argument("Latitude must be from -90.0 to 90.0");
        if ( !(coords.second >= -180. && coords.second <= 180.) )
            throw std::invalid_argument("Longitude must be from -180.0 to 180.0");

        coords_ = coords;
        if ( type_ == ControlPointType::NECESSARY )
            fine_ = 0.0; 
        else if ( type_ == ControlPointType::OPTIONAL )
            fine_ = fine;
    }

    const std::string& GetName() const
    {
        return name_;
    }
    ControlPointType GetType() const
    {
        return type_;
    }
    double GetFine() const
    {
        return fine_;
    }
    const std::pair<double, double>& GetCoords() const
    {
        return coords_;
    }
};


class Builder
{
public:
    virtual ~Builder() {};
    virtual void AddControlPoint(const ControlPoint&) = 0;
    virtual void Reset() = 0;
};

class TextBuilder : public Builder
{
private:
    std::string control_points_info;
    size_t control_points_count;
public:

    TextBuilder()
    {
        control_points_count = 0;
    }
    void Reset() override
    {
        control_points_info.clear();
        control_points_count = 0;
    }

    void AddControlPoint(const ControlPoint& cp) override
    {
        std::string cp_info = "[" + std::to_string(control_points_count + 1) + "]";
        cp_info += " Name: " + cp.GetName();

        std::pair<double, double> cp_coords = cp.GetCoords();
        cp_info += " Coords (" + std::to_string(cp_coords.first) + ", " + std::to_string(cp_coords.second) + ")";

        if ( cp.GetType() == ControlPointType::OPTIONAL )
            cp_info += " Fine: " + std::to_string(cp.GetFine()) + " h";
        else if ( cp.GetType() == ControlPointType::NECESSARY )
            cp_info += " SpecSection: UNCOMPLETED"; 
        cp_info += "\n";

        control_points_info += cp_info;
        control_points_count++;
    }

    std::string GetProduct()
    {
        std::string product = control_points_info;
        Reset();
        return product;
    }
};


class TotalFineBuilder : public Builder
{
private:
    double total_fine;
public:

    TotalFineBuilder()
    {
        total_fine = 0;
    }
    void Reset() override
    {
        total_fine = 0;
    }

    void AddControlPoint(const ControlPoint& cp) override
    {
        if ( cp.GetType() == ControlPointType::OPTIONAL )
            total_fine += cp.GetFine();
    }

    double GetProduct()
    {
        double product = total_fine;
        this->Reset();
        return product;
    }
};

class Director
{
private:
    std::shared_ptr<Builder> builder_;
public:
    
    void SetBuilder(std::shared_ptr<Builder> builder)
    {
        builder_ = builder;
    }

    void BuildProduct(const std::vector<ControlPoint>& control_points)
    {
        builder_->Reset();
        for (const auto& cp : control_points)
        {
            builder_->AddControlPoint(cp);
        }
    }
};