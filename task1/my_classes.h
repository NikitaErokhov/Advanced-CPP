#include "my_funcs.h"
#include <string>
#include <memory>
#include <vector>
#include <iostream>
#include <unordered_map>
#include <optional>

class Group;

class User
{
    std::string user_name = "Mister X";
    unsigned int id = 0;
    unsigned int age = 0;
    std::weak_ptr<Group> group;

public:

    User(const std::string& name_, unsigned int id_,  unsigned int age_);
    User(const std::string& name_, unsigned int id_, unsigned int age_, std::shared_ptr<Group> new_group);

    std::string GetUserName() const;
    unsigned int GetUserId() const;
    std::optional<unsigned int> GetUserGroupId() const;
    void PrintUserInfo() const;
};

class Group
{
    unsigned int id = 0;
    std::unordered_map<unsigned int, std::weak_ptr<User>> users;
public:
    Group(unsigned int id_);

    void AddUser(unsigned int user_id_, std::shared_ptr<User> user);
    void DeleteUser(unsigned int user_id_);
    unsigned int GetGroupId() const;
    void PrintGroupInfo() const;
};


class Manager
{
    std::unordered_map<unsigned int, std::shared_ptr<Group>> groups;
    std::unordered_map<unsigned int, std::shared_ptr<User>> users;

public:
    void CreateUser(const std::string& name_, unsigned int user_id_, unsigned int age_, std::optional<unsigned int> group_id_ );
    void DeleteUser(unsigned int user_id_);
    void GetUser(unsigned int user_id_) const;
    void AllUsers() ;
    
    void CreateGroup(unsigned int id_);
    void DeleteGroup(unsigned int group_id_);
    void GetGroup(unsigned int group_id_) const;
    void AllGroups() const;
};


class Utility
{
    Manager manager{};
public:
    void ExecuteCommand(const std::vector<std::string>& parsed_command);
    void Work();
};