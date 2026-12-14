#include <cassert>
#include <cstddef>
#include <string>
#include <cmath>
#include <algorithm>
#include <vector>

class Entity {
public:
    Entity(int i_health, std::string i_name) : health(i_health), name(i_name) {}

    virtual ~Entity() = default;

    virtual int get_health() const
    {
        return health;
    }

    virtual void set_health(int i_health)
    {
        health = i_health;
    }

    virtual std::string get_name() const
    {
        return name;
    }

    virtual void set_name(std::string i_name)
    {
        name = i_name;
    }

    virtual void taking_damage(int damage)
    {
        health -= damage;
    }

    virtual void attack(Entity* enemy) = 0;

    virtual void upgrade() = 0;

    virtual void prune() {}

    void take_turn(Entity* enemy)
    {
        attack_phase(enemy);
        defense_phase();
        regen_phase();
    }

protected:
    int health = 0;
    std::string name = "";

private:
    virtual void attack_phase(Entity* enemy)
    {
        attack(enemy);
    }

    virtual void defense_phase() {}

    virtual void regen_phase() {}
};

class Warrior : public Entity
{
public:
    Warrior(int i_health, std::string i_name, int i_strength) : Entity(i_health, i_name), strength(i_strength) {}

    Warrior(std::string i_name) : Entity(10, i_name), strength(3) {}

    Warrior() : Entity(10, "ork"), strength(3) {}

    void attack(Entity* enemy) override
    {
        enemy->taking_damage(strength);
    }

    void upgrade() override
    {
        strength += 1;
    }

    void taking_damage(int damage) override
    {
        health -= std::max(damage - strength, 0);
    }

    int get_strength() const
    {
        return strength;
    }

    void set_strength(int i_strength)
    {
        strength = i_strength;
    }

protected:
    int strength = 0;

private:
    void regen_phase() override
    {
        health += 1;
    }
};

class Warden : public Entity
{
public:
    Warden(int i_health, std::string i_name, int i_mana) : Entity(i_health, i_name), mana(i_mana) {}

    Warden(std::string i_name) : Entity(8, i_name), mana(6) {}

    Warden() : Entity(8, "elf"), mana(6) {}

    void attack(Entity* enemy) override
    {
        int used = std::min(3, mana);
        enemy->taking_damage(used);
        mana -= used;
    }

    void upgrade() override
    {
        mana += 3;
    }

    void taking_damage(int damage) override
    {
        health -= std::max(damage - magic_shield, 0);
        magic_shield -= std::min(magic_shield, damage);
    }

    void make_magic_shield(int used_mana)
    {
        int used = std::min(used_mana, mana);
        magic_shield += used;
        mana -= used;
    }

    int get_mana() const
    {
        return mana;
    }

    void set_mana(int i_mana)
    {
        mana = i_mana;
    }

    int get_magic_shield() const
    {
        return magic_shield;
    }

protected:
    int mana = 0;
    int magic_shield = 0;

private:
    void defense_phase() override
    {
        int used = std::min(2, mana);
        magic_shield += used;
        mana -= used;
    }

    void regen_phase() override
    {
        mana += 2;
    }
};

class Composite : public Entity
{
public:
    Composite() : Entity(0, "composite") {}

    ~Composite() override
    {
        for (auto entity : m_entities)
        {
            delete entity;
        }
    }

    void add(Entity* entity)
    {
        m_entities.push_back(entity);
    }

    std::size_t size() const
    {
        return m_entities.size();
    }

    void attack(Entity* enemy) override
    {
        for (auto entity : m_entities)
        {
            entity->attack(enemy);
        }
    }

    void upgrade() override
    {
        for (auto entity : m_entities)
        {
            entity->upgrade();
        }
    }

    void prune() override
    {
        for (auto entity : m_entities)
        {
            entity->prune();
        }

        for (auto it = m_entities.begin(); it != m_entities.end(); )
        {
            if ((*it)->get_health() <= 0)
            {
                delete *it;
                it = m_entities.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

private:
    std::vector<Entity*> m_entities;
};

class Fabric
{
public:
    virtual ~Fabric() = default;

    virtual Entity* make_default() = 0;

    virtual Entity* make(int health, std::string name, int stat) = 0;

    virtual Entity* make_with_name(std::string name) = 0;
};

class Fabric_warrior : public Fabric
{
public:
    Entity* make_default() override
    {
        return new Warrior;
    }

    Entity* make(int health, std::string name, int stat) override
    {
        return new Warrior(health, name, stat);
    }

    Entity* make_with_name(std::string name) override
    {
        return new Warrior(name);
    }
};

class Fabric_warden : public Fabric
{
public:
    Entity* make_default() override
    {
        return new Warden;
    }

    Entity* make(int health, std::string name, int stat) override
    {
        return new Warden(health, name, stat);
    }

    Entity* make_with_name(std::string name) override
    {
        return new Warden(name);
    }
};

int main()
{
    Fabric_warrior fw;
    Fabric_warden fd;

    Entity* w1 = fw.make_with_name("grom");
    Entity* w2 = fw.make(10, "durzo", 5);
    Entity* d1 = fd.make_with_name("thrand");

    assert(w1->get_name() == "grom" && w1->get_health() == 10);
    assert(w2->get_health() == 10);
    assert(d1->get_name() == "thrand" && d1->get_health() == 8);

    delete w1;
    delete w2;
    delete d1;

    {
        Warrior w = Warrior(10, "w", 1);
        Warden d = Warden(10, "d", 6);
        w.take_turn(&d);
        assert(d.get_health() == 9);
        assert(w.get_health() == 11);
        d.take_turn(&w);
        assert(w.get_health() == 9);
        assert(d.get_magic_shield() == 2);
        assert(d.get_mana() == 3);
    }

    {
        Composite squad;
        squad.add(new Warrior(0, "dead_ork", 3));
        squad.add(new Warrior(10, "alive_ork", 3));
        squad.add(new Warden(10, "alive_elf", 6));
        squad.prune();
        assert(squad.size() == 2);
    }

    {
        Composite squad;
        Warrior* w = new Warrior(10, "w", 3);
        Warden* d = new Warden(10, "d", 6);
        squad.add(w);
        squad.add(d);
        squad.upgrade();
        assert(w->get_strength() == 4);
        assert(d->get_mana() == 9);
    }

    {
        Composite squad;
        squad.add(new Warrior(10, "a", 3));
        squad.add(new Warden(10, "b", 6));
        Warden enemy = Warden(10, "e", 6);
        squad.take_turn(&enemy);
        assert(enemy.get_health() == 4);
    }
}