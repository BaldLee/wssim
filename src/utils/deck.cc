#include "utils/deck.hh"

namespace wssim {
void Deck::push_top(const Card& c) { __card_deque.push_front(c); }

void Deck::push_bottom(const Card& c) { __card_deque.push_back(c); }

Card Deck::pop_top() {
    auto top = __card_deque.front();
    __card_deque.pop_front();
    return top;
}

Card Deck::pop_bottom() {
    auto bottom = __card_deque.back();
    __card_deque.pop_back();
    return bottom;
}

std::string Deck::to_str() const {
    std::string ret("[");
    bool first = true;
    for (const auto& card : __card_deque) {
        if (!first) {
            ret += ",";
        }
        ret += card.to_str();
        first = false;
    }
    ret += "]";
    return ret;
}

void Deck::add_cards(int _level, int _type, int _trigger, int _count) {
    Card c(_level, _type, _trigger);
    for (int i = 0; i < _count; i++) {
        __card_deque.push_back(c);
    }
}

void Deck::add_deck2top(const Deck& deck) { add_cards2top(deck.__card_deque); }

void Deck::shuffle() {
    // Each thread owns its RNG so multi-threaded simulations do not race on a
    // shared static engine.
    thread_local std::mt19937 rng(std::random_device{}());
    std::shuffle(__card_deque.begin(), __card_deque.end(), rng);
}

double Deck::get_compression_rate() const {
    if (__card_deque.empty()) {
        return 0.0;
    }
    int cx_num = 0;
    for (const auto& card : __card_deque) {
        if (card.type() == Card::CLIMAX) {
            cx_num += 1;
        }
    }
    return static_cast<double>(cx_num) /
           static_cast<double>(__card_deque.size());
}

}  // namespace wssim
