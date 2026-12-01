#include "../include/clan.hpp"

#include <cassert>

int main()
{
    ClanManager manager;
    for (int user = 1; user <= 4; ++user)
    {
        manager.create(user);
    }

    manager.currentClan = 2;
    manager.unite(1, 2);
    manager.unite(3, 4);
    manager.unite(1, 3);

    assert(manager.count() == 1);
    assert(manager.are_in_same(1, 4));
    assert(manager.currentClan == manager.find(2));

    manager.disband(2);
    assert(manager.count() == 4);
    for (int user = 1; user <= 4; ++user)
    {
        assert(!manager.are_in_same(user, user == 1 ? 2 : 1));
        assert(manager.find(user) == user);
    }
}
