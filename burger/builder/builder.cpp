#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Burger
{
private:
    string bun;
    int countBun = 0;
    string patty;
    int countPatty = 0;
    string cheese;
    int countCheese = 0;
    string veggies;
    int countVeggies = 0;
    string sauce;
    int countSauce = 0;
    string drink;
    int countDrink = 0;
public:
    void setBun(const string& bun)
    {
        countBun++;
        this->bun = bun;
        //TODO: Надо будет делать проверку, что булка одна и та же
        //Ну или переписать(Короче учебная программа не для работы)
    }
    void setPatty(const string& patty)
    {
        countPatty++;
        this->patty = patty;
    }
    void setCheese(const string& cheese)
    {
        countCheese++;
        this->cheese = cheese;
    }
    void setVeggies(const string& veggies)
    {
        countVeggies++;
        this->veggies = veggies;
    }
    void setSauce(const string& sauce)
    {
        countSauce++;
        this->sauce = sauce;
    }
    void setDrink(const string& drink)
    {
        countDrink++;
        this->drink = drink;
    }

    void showOrder() const
    {
        cout << "Состав бургера: " << endl;
        cout << "\t- Булочка: " << "x" << countBun << " " << bun << endl;
        cout << "\t- Котлета: " << "x" << countPatty << " " << patty << endl;
        cout << "\t- Сыр: " << "x" << countCheese << " " << cheese << endl;
        cout << "\t- Овощи: " << "x" << countVeggies << " " << veggies << endl;
        cout << "\t- Соус: " << "x" << countSauce << " " << sauce << endl;
        cout << "\t- Напиток: " << "x" << countDrink << " " << drink << endl;
    }
};

class BurgerBuilder
{
protected:
    Burger* burger = nullptr;
public:
    virtual ~BurgerBuilder() {}
    void createBurger() { if (burger == nullptr) burger = new Burger(); }

    Burger* getBurger() { return burger; }
    virtual void buildBun() = 0;
    virtual void buildPatty() = 0;
    virtual void buildCheese() = 0;
    virtual void buildVeggies() = 0;
    virtual void buildSauce() = 0;
    virtual void buildDrink() = 0;
};
class classicBurger : public BurgerBuilder
{
public:
    void buildBun() override { burger->setBun("Классическая с кунжутом"); }
    void buildPatty() override { burger->setPatty("Говяжья котлета"); }
    void buildCheese() override { burger->setCheese("Чедер"); }
    void buildVeggies() override { burger->setVeggies("Салат, помидор, огурец"); }
    void buildSauce() override { burger->setSauce("Кутчуп и майонез"); }
    void buildDrink() override { burger->setDrink("Кока-Кола"); }
};
class veganBurger : public BurgerBuilder
{
public:
    void buildBun() override { burger->setBun("Цельнозерновая"); }
    void buildPatty() override { burger->setPatty("Соевая котлета"); }
    void buildCheese() override { burger->setCheese("Веганский сыр"); }
    void buildVeggies() override { burger->setVeggies("Авокадоб, шпинат, грибы"); }
    void buildSauce() override { burger->setSauce("Веганский Майонез и горчица"); }
    void buildDrink() override { burger->setDrink("Спрайт"); }
};
class spicyBurger : public BurgerBuilder
{
public:
    void buildBun() override { burger->setBun("Острая булка с перцем"); }
    void buildPatty() override { burger->setPatty("Куриная котлета с чили"); }
    void buildCheese() override { burger->setCheese("Пеппер джек"); }
    void buildVeggies() override { burger->setVeggies("Халапеньо, лук, салат"); }
    void buildSauce() override { burger->setSauce("Острый соус"); }
    void buildDrink() override { burger->setDrink("Маунтин дьюн"); }
};
class Cashier
{
private:
    BurgerBuilder* builder;
public:
    void setBurger(BurgerBuilder* builder) { this->builder = builder; }
    Burger* assemble()
    {
        builder->createBurger();
        builder->buildBun();
        builder->buildPatty();
        builder->buildCheese();
        builder->buildVeggies();
        builder->buildSauce();
        builder->buildDrink();
        return builder->getBurger();
    }
};

int main()
{
    setlocale(LC_ALL, "RUS");
    Cashier cashier;
    
    classicBurger classicBurger;
    cashier.setBurger(&classicBurger);
    Burger* classicBuilder = cashier.assemble();
    classicBuilder->showOrder();

    veganBurger veganBurger;
    cashier.setBurger(&veganBurger);
    Burger* veganBuilder = cashier.assemble();
    veganBuilder->showOrder();

    spicyBurger spicyBurger;
    cashier.setBurger(&spicyBurger);
    Burger* spicyBurgerBuilder = cashier.assemble();
    spicyBurgerBuilder->showOrder();

    delete classicBuilder, veganBuilder, spicyBurgerBuilder;
}