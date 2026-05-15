#include "my_classes.h"


// -------------User-------------
User::User(
        const std::string& name_, 
        unsigned int id_, 
        unsigned int age_
    ): user_name(name_), id(id_), age(age_)
{}

User::User(
        const std::string& name_, 
        unsigned int id_, 
        unsigned int age_,
        std::shared_ptr<Group> new_group
    ): user_name(name_), id(id_), age(age_), group(new_group)
{}

std::string User::GetUserName() const
{
    return user_name;
}

unsigned int User::GetUserId() const
{
    return id;
}
std::optional<unsigned int> User::GetUserGroupId() const
{
    if ( !group.expired() )
    {
        auto shared_group = group.lock();
        return shared_group->GetGroupId();
    }
    return std::nullopt;
}
void User::PrintUserInfo() const
{
    for( int i = 0 ; i < 35 ; ++i)
    {
        std::cout<<"-";
    }
    std::cout<<std::endl;

    std::cout << "Information about user ID-" << id << std::endl;
    std::cout << "User name: " << user_name << std::endl;
    std::cout << "User age: " << age << std::endl;
    if ( !group.expired() )
    {
        auto shared_group = group.lock();
        std::cout << "In group: " << shared_group->GetGroupId() << std::endl;
    }

    for( int i = 0 ; i < 35 ; ++i)
    {
        std::cout<<"-";
    }
    std::cout<<std::endl;
}


// -------------Group-------------
Group::Group(unsigned int id_): id(id_){};

void Group::AddUser(unsigned int user_id_, std::shared_ptr<User> user)
{
    users[user_id_] = user;
}
void Group::DeleteUser(unsigned int user_id_)
{
    users.erase(user_id_);
}

unsigned int Group::GetGroupId() const
{
    return id;
}

void Group::PrintGroupInfo() const
{
    for( int i = 0 ; i < 35 ; ++i)
    {
        std::cout<<"=";
    }
    std::cout<<std::endl;

    std::cout << "Information about group ID-" << id << std::endl;
    std::cout << "Members count: " << users.size() << std::endl;
    if ( users.size() != 0 )
    {
        std::cout << "Members:"<< std::endl;

        for (auto user_iter = users.begin(); user_iter != users.end();) {
            if ( !user_iter->second.expired() ) {
                auto user_shared = user_iter->second.lock();
                std::cout << " > " << user_shared->GetUserName() << " ID-" << user_shared->GetUserId() << std::endl;
                ++user_iter;
            }
        }
    }
    
    for( int i = 0 ; i < 35 ; ++i)
    {
        std::cout<<"=";
    }
    std::cout<<std::endl;

}


// -------------Manager-------------
void Manager::CreateUser(const std::string& name_, unsigned int user_id_, unsigned int age_, std::optional<unsigned int> group_id_ )
{
    if ( users.find(user_id_) != users.end() )
    {
        std::cout << "\n    [ERR] User with ID=" << user_id_ << " already exists"<< std::endl;
        return;
    }
    if ( group_id_.has_value() )
    {
        if ( groups.find(group_id_.value()) != groups.end() )
        {
            users[user_id_] = std::make_shared<User>(User(name_, user_id_, age_, groups.at(group_id_.value())));
            groups.at(group_id_.value())->AddUser(user_id_, users.at(user_id_));
        } else
        {
            std::cout << "\n    [ERR] No Group with ID=" << group_id_.value() << std::endl;
            return;
        }
    }
    else
    {
        users[user_id_] = std::make_shared<User>(User(name_, user_id_, age_)); 
    }
}
void Manager::DeleteUser(unsigned int user_id_)
{
    if ( users.find(user_id_) != users.end() )
    {
        std::optional<unsigned int> group_id = users.at(user_id_)->GetUserGroupId();
        if( group_id.has_value() )
            groups.at(group_id.value())->DeleteUser(user_id_);
        users.erase(user_id_);
    } else
    {
        std::cout << "\n    [ERR] No User with ID=" << user_id_ << std::endl;
        return;
    }
}
void Manager::GetUser(unsigned int user_id_) const
{
    if ( users.find(user_id_) != users.end() )
    {
        users.at(user_id_)->PrintUserInfo();
    } else
    {
        std::cout << "\n    [ERR] No User with ID=" << user_id_ << std::endl;
        return;
    }
}
void Manager::AllUsers()
{
    if ( users.size() == 0 )
    {
        std::cout << "No users!"<< std::endl;
        return;
    }

    for( const auto& pair : users)
    {
        pair.second->PrintUserInfo();
    }
}

void Manager::CreateGroup(unsigned int group_id_)
{
    if ( groups.find(group_id_) != groups.end() )
    {
        std::cout << "\n    [ERR] Group with ID=" << group_id_ << " already exists"<< std::endl;
        return;
    }
    groups[group_id_] = std::make_shared<Group>(Group(group_id_));
}
void Manager::DeleteGroup(unsigned int group_id_)
{
    if ( groups.find(group_id_) != groups.end() )
    {
        groups.erase(group_id_);
    } else
    {
        std::cout << "\n    [ERR] No Group with ID=" << group_id_ << std::endl;
        return;
    }
}
void Manager::GetGroup(unsigned int group_id_) const
{
    if ( groups.find(group_id_) != groups.end() )
    {
        groups.at(group_id_)->PrintGroupInfo();
    } else
    {
        std::cout << "\n    [ERR] No Group with ID=" << group_id_ << std::endl;
        return;
    }
}
void Manager::AllGroups() const
{
    if ( groups.size() == 0 )
    {
        std::cout << "No groups!"<< std::endl;
        return;
    }
    for( const auto& pair : groups)
    {
        pair.second->PrintGroupInfo();
    }
}


// -------------Utility-------------
void Utility::ExecuteCommand(const std::vector<std::string>& parsed_command)
{
    std::string fun_name = parsed_command[0];
    int args_count = parsed_command.size() - 1;
    if ( fun_name == "createUser" )
    {
        if ( args_count == 3 )
        {
            int user_id = stoi(parsed_command[1]);
            if ( user_id < 0 )
            {
                std::cout << "\n    [ERR] Argument {userId} must be non-negative, not " << user_id << std::endl;
                return;
            }
            std::string user_name = parsed_command[2];
            int age = stoi(parsed_command[3]);
            if ( age < 0 )
            {
                std::cout << "\n    [ERR] Argument {userAge} must be non-negative, not " << age << std::endl;
                return;
            }
            manager.CreateUser(user_name, user_id, age, std::nullopt);
        } else if ( args_count == 4 )
        {
            int user_id = stoi(parsed_command[1]);
            if ( user_id < 0 )
            {
                std::cout << "\n    [ERR] Argument {userId} must be non-negative, not " << user_id << std::endl;
                return;
            }
            std::string user_name = parsed_command[2];
            int age = stoi(parsed_command[3]);
            if ( age < 0 )
            {
                std::cout << "\n    [ERR] Argument {userAge} must be non-negative, not " << age << std::endl;
                return;
            }
            int group_id = stoi(parsed_command[4]);
            if ( group_id < 0 )
            {
                std::cout << "\n    [ERR] Argument {groupId} must be non-negative, not " << group_id << std::endl;
                return;
            }
            manager.CreateUser(user_name, user_id, age, group_id);
        } else
        {
            std::cout << "\n    [ERR] Incorrect argument number for function: createUser, expected 3|4, got " << args_count << std::endl;
            return;
        }

    } else if ( fun_name == "deleteUser" )
    {
        if ( args_count == 1 )
        {
            int user_id = stoi(parsed_command[1]);
            if ( user_id < 0 )
            {
                std::cout << "\n    [ERR] Argument {userId} must be non-negative, not " << user_id << std::endl;
                return;
            }
            manager.DeleteUser(user_id);
        } else
        {
            std::cout << "\n    [ERR] Incorrect argument number for function: deleteUser, expected 1, got " << args_count << std::endl;
            return;
        }

    } else if ( fun_name == "getUser" )
    {
        if ( args_count == 1 )
        {
            int user_id = stoi(parsed_command[1]);
            if ( user_id < 0 )
            {
                std::cout << "\n    [ERR] Argument {userId} must be non-negative, not " << user_id << std::endl;
                return;
            }
            manager.GetUser(user_id);
        } else
        {
            std::cout << "\n    [ERR] Incorrect argument number for function: getUser, expected 1, got " << args_count << std::endl;
            return;
        }

    } else if ( fun_name == "allUsers")
    {
        if ( args_count == 0 )
        {
            manager.AllUsers();
        } else
        {
            std::cout << "\n    [ERR] Incorrect argument number for function: allUsers, expected 0, got " << args_count << std::endl;
            return;
        }

    } else if ( fun_name == "createGroup")
    {
        if ( args_count == 1 )
        {
            int group_id = stoi(parsed_command[1]);
            if ( group_id < 0 )
            {
                std::cout << "\n    [ERR] Argument {groupId} must be non-negative, not " << group_id << std::endl;
                return;
            }
            manager.CreateGroup(group_id);
        } else
        {
            std::cout << "\n    [ERR] Incorrect argument number for function: createGroup, expected 1, got " << args_count << std::endl;
            return;
        }

    } else if ( fun_name == "deleteGroup")
    {
        if ( args_count == 1 )
        {
            int group_id = stoi(parsed_command[1]);
            if ( group_id < 0 )
            {
                std::cout << "\n    [ERR] Argument {groupId} must be non-negative, not " << group_id << std::endl;
                return;
            }
            manager.DeleteGroup(group_id);
        } else
        {
            std::cout << "\n    [ERR] Incorrect argument number for function: deleteGroup, expected 1, got " << args_count << std::endl;
            return;
        }
    } else if ( fun_name == "getGroup")
    {
        if ( args_count == 1 )
        {
            int group_id = stoi(parsed_command[1]);
            if ( group_id < 0 )
            {
                std::cout << "\n    [ERR] Argument {groupId} must be non-negative, not " << group_id << std::endl;
                return;
            }
            manager.GetGroup(group_id);
        } else
        {
            std::cout << "\n    [ERR] Incorrect argument number for function: getGroup, expected 1, got " << args_count << std::endl;
            return;
        }
    } else if ( fun_name == "allGroups")
    {
        if ( args_count == 0 )
        {
            manager.AllGroups();
        } else
        {
            std::cout << "\n    [ERR] Incorrect argument number for function: allGroups, expected 0, got " << args_count << std::endl;
            return;
        }
    } else
    {
        std::cout << "\n    [ERR] Unknown command name: " << fun_name << std::endl;
        std::cout << "          Please review the commandsList" << std::endl;
        return;
    }
}

void Utility::Work()
{
    std::cout << "-----------Welcome to User-Group utility-----------" << std::endl;
    std::cout << "Commands's list:" << std::endl;
    std::cout << " createUser {userId} {userName} {userAge} [groupId]" << std::endl;
    std::cout << " deleteUser {userId}" << std::endl;
    std::cout << " allUsers" << std::endl;
    std::cout << " getUser {userId}" << std::endl;
    std::cout << " createGroup {groupId}" << std::endl;
    std::cout << " deleteGroup {groupId}" << std::endl;
    std::cout << " allGroups" << std::endl;
    std::cout << " getUser {groupId}\n" << std::endl;
    std::cout << " commandsList" << std::endl;
    std::cout << " exit" << std::endl;
    std::cout << "---------------------------------------------------" << std::endl;
    
    while ( 1 )
    {
        std::cout << "Type command-> ";
        std::string command{};
        std::getline(std::cin, command);
        if ( command == "exit" )
        {
            std::cout << "Finalize work..." << std::endl;
            break;
        }
        if ( command == "commandsList" )
        {
            std::cout << "\nCommands's list:" << std::endl;
            std::cout << " createUser {userId} {userName} {userAge} [groupId]" << std::endl;
            std::cout << " deleteUser {userId}" << std::endl;
            std::cout << " allUsers" << std::endl;
            std::cout << " getUser {userId}" << std::endl;
            std::cout << " createGroup {groupId}" << std::endl;
            std::cout << " deleteGroup {groupId}" << std::endl;
            std::cout << " allGroups" << std::endl;
            std::cout << " getUser {groupId}\n" << std::endl;
            std::cout << " commandsList" << std::endl;
            std::cout << " exit" << std::endl;
            std::cout << "---------------------------------------------------" << std::endl;
            continue;
        }
        ExecuteCommand(ParseString(command, ' '));
    }
}