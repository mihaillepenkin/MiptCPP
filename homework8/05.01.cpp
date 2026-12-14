#include <string>
#include <utility>
#include <cassert>

////////////////////////////////////////////////////

// chapter : Software Engineering Patterns

////////////////////////////////////////////////////

// content : Gang Of Four (GOF) Patterns
//
// content : Pattern Builder

////////////////////////////////////////////////////

struct Entity
{
    int x = 0, y = 0;
};

struct Person {
    std::string name = "";
    int age = 0;
    int grade = 0;
};

////////////////////////////////////////////////////

class Builder
{
public :

    virtual ~Builder() {
        delete m_person;
    }

//  -------------------------------

    Person * get () {
        return std::exchange(m_person, new Person);
    }

    //Person * get() const {
    //    return m_person;
    //}

    //void clear() {
    //    delete m_person;
    //    m_person = new Person;
    //}

    Builder & age(int i_age) {
        m_person->age = i_age;
        return *this;
    }

    Builder & name(std::string i_name) {
        m_person->name = i_name;
        return *this;
    }

    Builder & grade(int i_grade) {
        m_person->grade = i_grade;
        return *this;
    }

    

//  -------------------------------

protected :

    Person * m_person = new Person;
};

////////////////////////////////////////////////////

int main() {
    Builder builder = Builder();

    // ---------------------------------------------------------
    // Тест 1: Полное заполнение и проверка возвращаемого объекта
    // ---------------------------------------------------------
    Person* p1 = builder.name("Alice").age(20).grade(5).get();
    
    assert(p1 != nullptr && "Указатель не должен быть нулевым");
    assert(p1->name == "Alice" && "Имя не совпадает");
    assert(p1->age == 20 && "Возраст не совпадает");
    assert(p1->grade == 5 && "Класс не совпадает");

    // ---------------------------------------------------------
    // Тест 2: Проверка сброса состояния (Reuse)
    // После get() билдер должен создать НОВЫЙ объект с дефолтными значениями
    // ---------------------------------------------------------
    Person* p2 = builder.name("Bob").get(); // Заполняем только имя
    
    assert(p2 != nullptr && "Указатель p2 не должен быть нулевым");
    assert(p2 != p1 && "Это должен быть совершенно новый объект в памяти");
    
    assert(p2->name == "Bob" && "Имя не совпадает");
    assert(p2->age == 0 && "Возраст должен быть сброшен в 0 (дефолтное значение)");
    assert(p2->grade == 0 && "Класс должен быть сброшен в 0 (дефолтное значение)");

    // ---------------------------------------------------------
    // Тест 3: Частичное заполнение с другим порядком вызовов
    // ---------------------------------------------------------
    Person* p3 = builder.grade(11).age(16).get(); // Имя не заполняем
    
    assert(p3 != nullptr);
    assert(p3 != p2);
    assert(p3->name == "" && "Имя должно остаться пустой строкой по умолчанию");
    assert(p3->age == 16);
    assert(p3->grade == 11);

    // ---------------------------------------------------------
    // Очистка памяти (владелец указателей теперь main)
    // ---------------------------------------------------------
    delete p1;
    delete p2;
    delete p3;
    
    // Деструктор builder автоматически удалит последний созданный 
    // внутри него пустой объект Person (после последнего get())
}

////////////////////////////////////////////////////