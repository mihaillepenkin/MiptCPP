////////////////////////////////////////////////////

// chapter : Software Engineering Patterns

////////////////////////////////////////////////////

// content : Pattern Decorator

////////////////////////////////////////////////////

#include <print>

////////////////////////////////////////////////////

class Entity
{
public :

    virtual ~Entity() = default;

//  ------------------------------

    virtual void test() const = 0;
};

////////////////////////////////////////////////////

class Client : virtual public Entity
{
public :

    void test() const override
    {
        std::print("Client::test\n");
    }
};

////////////////////////////////////////////////////

class Server : virtual public Entity
{
public :

    void test() const override
    {
        std::print("Server::test\n");
    }
};

////////////////////////////////////////////////////

template <typename T> class Decorator : private T, virtual public Entity
{
public :

//  ------------------------------------------------

    void test() const override
    {
        std::print("Decorator::test : ");

        T::test();
    }


};

////////////////////////////////////////////////////

int main()
{
    Entity * entity_1 = new Decorator<Client>;
    Entity * entity_2 = new Decorator<Server>;

    entity_1->test();   // Decorator::test : Client::test
    entity_2->test();   // Decorator::test : Server::test

    delete entity_1;
    delete entity_2;
}

////////////////////////////////////////////////////