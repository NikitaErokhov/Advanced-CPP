#include <memory>
#include <vector>
#include <exception>
#include <stdexcept>
#include <unordered_set>

enum class ImplType
{
    VECTOR = 0,
    STD
};

template <class T>
class SetImplementation {
public:
    virtual ~SetImplementation() = default;
    virtual ImplType GetType() const = 0;
    virtual void Add(const T& element) = 0;
    virtual void Remove(const T& element) = 0;
    virtual bool Contains(const T& element) const = 0;
    virtual size_t Size() const = 0;
    virtual std::vector<T> GetAllElements() const = 0;
    virtual std::unique_ptr<SetImplementation<T>> Union(const SetImplementation<T>& rhs) const = 0;
    virtual std::unique_ptr<SetImplementation<T>> Intersection(const SetImplementation<T>& rhs) const = 0;
};

template <class T>
class SetSTDImplementation;

template <class T>
class SetVectorImplementation : public SetImplementation<T>
{
private:
    std::vector<T> set_vector;
public:

    ImplType GetType() const override
    {
        return ImplType::VECTOR;
    }
    void Add(const T& element) override
    {
        if ( !Contains(element) )
            set_vector.push_back(element);
        else
            throw std::invalid_argument("The object is already contained in the set");

    }
    bool Contains(const T& element) const override
    {
        for (const auto& elem : set_vector)
        {
            if (elem == element)
            {
                return true;
            }
        }
        return false;
    }
    void Remove(const T& element) override
    {
        int idx = -1;
        for (size_t i = 0 ; i < set_vector.size() ; ++i)
        {
            if (set_vector[i] == element)
            {
                idx = i;
                break;
            }
        }
        if ( idx >= 0 )
            set_vector.erase(set_vector.begin() + idx);
        else
            throw std::invalid_argument("The object is not contained in the set");
    }
    size_t Size() const override
    {
        return set_vector.size();
    }

    std::vector<T> GetAllElements() const override
    {
        return set_vector;
    }
    std::unique_ptr<SetImplementation<T>> Union(const SetImplementation<T>& rhs) const override 
    {
        std::unique_ptr<SetImplementation<T>> result = std::make_unique<SetSTDImplementation<T>>();

        for (const auto& elem : set_vector) 
            result->Add(elem);
        for (const auto& elem : rhs.GetAllElements())
        {
            if (!result->Contains(elem)) 
                result->Add(elem);
        }
        return result;
    }

    std::unique_ptr<SetImplementation<T>> Intersection(const SetImplementation<T>& rhs) const override 
    {
        std::unique_ptr<SetImplementation<T>> result = std::make_unique<SetVectorImplementation<T>>();
        for (const auto& elem : set_vector) 
        {
            if (rhs.Contains(elem)) 
                result->Add(elem);
        }
        return result;
    }

};

template <class T>
class SetSTDImplementation : public SetImplementation<T>
{
private:
    std::unordered_set<T> set_;
public:

    ImplType GetType() const override
    {
        return ImplType::STD;
    }
    void Add(const T& element) override
    {
        auto result = set_.insert(element);
        if ( !result.second ) 
            throw std::invalid_argument("The object is already contained in the set");
    }
    bool Contains(const T& element) const override
    {
        return (set_.find(element) != set_.end());
    }
    void Remove(const T& element) override
    {
        if ( !Contains(element) )
            throw std::invalid_argument("The object is not contained in the set");
        set_.erase(element);
    }
    size_t Size() const override
    {
        return set_.size();
    }

    std::vector<T> GetAllElements() const override
    {
        std::vector<T> elements;
        for (const auto& elem : set_)
            elements.push_back(elem);
        return elements;
    }
    std::unique_ptr<SetImplementation<T>> Union(const SetImplementation<T>& rhs) const override 
    {
        std::unique_ptr<SetImplementation<T>> result = std::make_unique<SetSTDImplementation<T>>();

        for (const auto& elem : GetAllElements()) 
            result->Add(elem);
        for (const auto& elem : rhs.GetAllElements())
        {
            if (!result->Contains(elem)) 
                result->Add(elem);
        }
        return result;
    }
    std::unique_ptr<SetImplementation<T>> Intersection(const SetImplementation<T>& rhs) const override 
    {
        std::unique_ptr<SetImplementation<T>> result = std::make_unique<SetSTDImplementation<T>>();
        for (const auto& elem : GetAllElements()) 
        {
            if (rhs.Contains(elem)) 
                result->Add(elem);
        }
        return result;
    }

};


template <class T>
class SetAbstraction
{
private:
    size_t transition_size = 10;
    std::unique_ptr<SetImplementation<T>> implementation_;
    void UpdateImpl()
    { 
        size_t current_size = implementation_->Size();
        ImplType type = implementation_->GetType();

        if (current_size > transition_size && type!=ImplType::STD) {
            auto new_impl = std::make_unique<SetSTDImplementation<T>>();
            for (const auto& elem : implementation_->GetAllElements())
            {
                new_impl->Add(elem);
            }
            implementation_ = std::move(new_impl);
        }
        else if (current_size < transition_size && type!=ImplType::VECTOR) {
            auto new_impl = std::make_unique<SetVectorImplementation<T>>();
            for (const auto& elem : implementation_->GetAllElements()) 
            {
                new_impl->Add(elem);
            }
            implementation_ = std::move(new_impl);
        }
    }

public:
    explicit SetAbstraction(std::unique_ptr<SetImplementation<T>> impl) 
    : implementation_(std::move(impl)) 
    {
        UpdateImpl();
    }
    void Add(const T& element) 
    {
        implementation_->Add(element);
        UpdateImpl();
    }
    void Remove(const T& element) 
    { 
        implementation_->Remove(element); 
        UpdateImpl();
    }
    bool Contains(const T& element) const 
    { 
        return implementation_->Contains(element); 
    }
    size_t Size() const 
    { 
        return implementation_->Size(); 
    }
    std::unique_ptr<SetAbstraction<T>> Union(const SetAbstraction<T>& rhs) const 
    {
        auto result = implementation_->Union(*rhs.implementation_);
        return std::make_unique<SetAbstraction<T>>(std::move(result));
    }
    std::unique_ptr<SetAbstraction<T>> Intersection(const SetAbstraction<T>& rhs) const 
    {
        auto result = implementation_->Intersection(*rhs.implementation_);
        return std::make_unique<SetAbstraction<T>>(std::move(result));
    }
};
