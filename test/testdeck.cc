#include <cassert>
#include <vector>

#include "utils/deck.hh"

using namespace wssim;

void test0() {
    std::cout << "test0" << std::endl;
    Deck d;
    d.push_top(Card(0, Card::CHAR, 0));
    d.push_top(Card(1, Card::CHAR, 0));
    d.push_top(Card(2, Card::CHAR, 0));
    d.push_top(Card(0, Card::CLIMAX, 0));
    d.push_top(Card(0, Card::CLIMAX, 1));
    d.push_top(Card(0, Card::CLIMAX, 2));
    d.print();
    d.shuffle();
    d.print();
    assert(d.size() == 6);
    assert(d.peek_top().level() == 0 || d.peek_top().level() == 1 ||
           d.peek_top().level() == 2);
}

void test1() {
    std::cout << "test1" << std::endl;
    Deck a;
    Deck b;
    a.push_top(Card(0, Card::CHAR, 0));
    a.push_top(Card(0, Card::CHAR, 0));
    a.push_top(Card(0, Card::CHAR, 0));
    std::cout << "a";
    a.print();
    b = std::move(a);
    std::cout << "a";
    a.print();
    std::cout << "b";
    b.print();
    a.clear();
    std::cout << "a";
    a.print();
    std::cout << "b";
    b.print();
}

void test2() {
    std::cout << "test2" << std::endl;
    Deck da;
    da.add_cards(1, Card::CHAR, 0, 4);
    da.add_cards(0, Card::CLIMAX, 1, 4);
    da.print();
    std::cout << da.to_str() << std::endl;
    assert(da.get_compression_rate() == 0.5);
    assert(da.to_str().back() == ']');
    assert(da.to_str().find(",]") == std::string::npos);
}

void test3() {
    std::cout << "test3" << std::endl;
    Deck d;
    assert(d.get_compression_rate() == 0.0);

    // <TOP> a b <BOTTOM>
    d.add_cards(0, Card::CHAR, 0, 2);
    assert(d.pop_bottom().level() == 0);
    assert(d.size() == 1);
    d.clear();

    d.push_top(Card(1, Card::CHAR, 0));
    d.push_bottom(Card(2, Card::CHAR, 0));
    assert(d.peek_top().level() == 1);
    assert(d.peek_bottom().level() == 2);
    assert(d.pop_top().level() == 1);
    assert(d.pop_bottom().level() == 2);

    std::vector<Card> cards{Card(3, Card::CHAR, 0), Card(4, Card::CHAR, 0)};
    d.add_cards2top(cards);
    assert(d.size() == 2);
    assert(d.pop_top().level() == 3);
    assert(d.pop_top().level() == 4);

    Deck other;
    other.push_top(Card(5, Card::CHAR, 0));
    other.push_top(Card(6, Card::CHAR, 0));
    d.add_deck2top(other);
    assert(d.pop_top().level() == 6);
    assert(d.pop_top().level() == 5);
}

int main() {
    test0();
    test1();
    test2();
    test3();
    return 0;
}