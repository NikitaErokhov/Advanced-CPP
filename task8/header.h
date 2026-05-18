#include <iostream>
#include <string>
#include <map>
#include <memory>
#include <unordered_map>

class Expression 
{
public:
    virtual ~Expression() = default;
    virtual std::string GetPrintable() const = 0;
    virtual double Calculate(const std::map<std::string, double>& context) const = 0;
};

// ConcreteLeaf
class Constant : public Expression 
{
private:
    double value_;
public:
    Constant(double value) : value_(value) {}

    std::string GetPrintable() const override 
    { 
        return std::to_string(value_); 
    }

    double Calculate(const std::map<std::string, double>&) const override 
    { 
        return value_; 
    }
};

// ConcreteLeaf
class Variable : public Expression 
{
private:
    std::string name_;
public:
    Variable(const std::string& name) : name_(name) {}

    std::string GetPrintable() const override 
    { 
        return name_; 
    }

    double Calculate(const std::map<std::string, double>& ctx) const override 
    {
        auto it = ctx.find(name_);
        if ( it == ctx.end() )
        {
            throw std::runtime_error("Variable is not in context!");
        } else
        {
            return it->second;
        }
    }
};

// Composite
class BinaryOperation : public Expression 
{
protected:
    std::shared_ptr<Expression> lhs_;
    std::shared_ptr<Expression> rhs_;
    std::string symbol_;
public:
    BinaryOperation(std::shared_ptr<Expression> lhs, std::shared_ptr<Expression> rhs, std::string symbol)
    : lhs_(lhs), rhs_(rhs), symbol_(symbol) {}

    std::string GetPrintable() const override 
    { 
        return "(" + lhs_->GetPrintable() + " " + symbol_ + " " + rhs_->GetPrintable() + ")"; 
    }
};

// ConscreteComposite
class Addition : public BinaryOperation 
{
public:
    Addition(std::shared_ptr<Expression> l, std::shared_ptr<Expression> r)
    : BinaryOperation(l, r, "+") {}
    
    double Calculate(const std::map<std::string, double>& ctx) const override 
    {
        return lhs_->Calculate(ctx) + rhs_->Calculate(ctx);
    }
};

// ConscreteComposite
class Subtraction : public BinaryOperation 
{
public:
    Subtraction(std::shared_ptr<Expression> l, std::shared_ptr<Expression> r)
    : BinaryOperation(l, r, "-") {}
    
    double Calculate(const std::map<std::string, double>& ctx) const override 
    {
        return lhs_->Calculate(ctx) - rhs_->Calculate(ctx);
    }
};

// ConscreteComposite
class Multiplication : public BinaryOperation 
{
public:
    Multiplication(std::shared_ptr<Expression> l, std::shared_ptr<Expression> r)
    : BinaryOperation(l, r, "*") {}

    double Calculate(const std::map<std::string, double>& ctx) const override 
    {
        return lhs_->Calculate(ctx) * rhs_->Calculate(ctx);
    }
};

// ConscreteComposite
class Division : public BinaryOperation 
{
public:
    Division(std::shared_ptr<Expression> l, std::shared_ptr<Expression> r)
    : BinaryOperation(l, r, "/") {}

    double Calculate(const std::map<std::string, double>& ctx) const override 
    {
        if ( rhs_->Calculate(ctx) == 0.0 )
            throw std::runtime_error("Division by zero!");
        return lhs_->Calculate(ctx) / rhs_->Calculate(ctx);
    }
};

// FlyweightFactory
class ExpressionFactory 
{
private:
    std::unordered_map<std::string, std::shared_ptr<Variable>> variables_;
    std::unordered_map<double, std::shared_ptr<Constant>> constants_;
public:
    ExpressionFactory() 
    {
        for (int i = -5 ; i <= 256 ; ++i) 
        {
            constants_[i] = std::make_shared<Constant>(i);
        }
    }

    std::shared_ptr<Constant> CreateConstant(double value) 
    {
        if ( constants_.find(value) == constants_.end() ) 
        {
            constants_[value] = std::make_shared<Constant>(value);
        }
        return constants_[value];
    }

    std::shared_ptr<Variable> CreateVariable(const std::string& name) 
    {
        if ( variables_.find(name) == variables_.end() ) 
        {
            variables_[name] = std::make_shared<Variable>(name);
        }
        return variables_[name];
    }
};