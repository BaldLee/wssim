#include "utils/player.hh"

namespace wssim {
bool Player::levelup_check() {
  bool leveled = false;
  while (__clock.size() >= 7) {
    std::vector<Card> group;
    group.reserve(7);
    for (int i = 0; i < 7; i++) {
      group.push_back(__clock.pop_top());
    }
    std::size_t index_to_level = 0;
    for (int i = 6; i >= 0; i--) {
      if (group[static_cast<std::size_t>(i)].type() != Card::CLIMAX) {
        index_to_level = static_cast<std::size_t>(i);
        break;
      }
    }
    for (std::size_t i = 0; i < group.size(); i++) {
      if (i == index_to_level) {
        __level.push_top(group[i]);
      } else {
        __waiting_room.push_top(group[i]);
      }
    }
    leveled = true;
  }
  return leveled;
}

void Player::set_hp(const int hp) {
  __clock.clear();
  __level.clear();
  __level.add_cards(0, Card::CHAR, 0, hp / 7);
  __clock.add_cards(0, Card::CHAR, 0, hp % 7);
}

bool Player::refresh_check() {
  if (__deck.size() > 0) {
    return false;
  }
  if (__waiting_room.size() == 0) {
    return false;
  }
  __deck = std::move(__waiting_room);
  __waiting_room.clear();
  __deck.shuffle();
  __clock.push_top(__deck.pop_top());
  levelup_check();
  return true;
}

void Player::shuffle_deck() { __deck.shuffle(); }

bool Player::take_damage(const int damage) {
  bool canceled = false;
  std::vector<Card> tmp;
  for (int i = 0; i < damage; i++) {
    if (__deck.is_empty()) {
      refresh_check();
      if (__deck.is_empty()) {
        break;
      }
    }
    auto card = __deck.pop_top();
    tmp.push_back(card);
    refresh_check();
    if (card.type() == Card::CLIMAX) {
      canceled = true;
      break;
    }
  }
  if (canceled) {
    __waiting_room.add_cards2top(tmp);
  } else {
    __clock.add_cards2top(tmp);
    levelup_check();
  }
  return canceled;
}

// MAR/S124-026: unlike normal damage, cards revealed for canceled damage are
// still put into the clock; cards for non-canceled damage go to the waiting
// room instead of the clock.
bool Player::take_max_damage(const int damage) {
  bool canceled = false;
  std::vector<Card> tmp;
  for (int i = 0; i < damage; i++) {
    if (__deck.is_empty()) {
      refresh_check();
      if (__deck.is_empty()) {
        break;
      }
    }
    auto card = __deck.pop_top();
    tmp.push_back(card);
    refresh_check();
    if (card.type() == Card::CLIMAX) {
      canceled = true;
      break;
    }
  }
  if (!canceled) {
    __waiting_room.add_cards2top(tmp);
  } else {
    __clock.add_cards2top(tmp);
    levelup_check();
  }
  return canceled;
}

int Player::trigger() {
  if (__deck.is_empty()) {
    refresh_check();
    if (__deck.is_empty()) {
      return 0;
    }
  }
  auto card = __deck.pop_top();
  __stock.push_top(card);
  refresh_check();
  return card.trigger();
}

bool Player::attack(Player &def, const int soul, const int trigger_count) {
  int addon = 0;
  for (int i = 0; i < trigger_count; i++) {
    addon += trigger();
  }
  return def.take_damage(soul + addon);
}

int Player::take_michiru(const int count) {
  int res = 0;
  for (int i = 0; i < count; i++) {
    if (__deck.is_empty()) {
      refresh_check();
      if (__deck.is_empty()) {
        break;
      }
    }
    auto card = __deck.pop_bottom();
    __waiting_room.push_top(card);
    if (card.type() == Card::CLIMAX) {
      res += 1;
    }
    refresh_check();
  }
  return res;
}

void Player::pop_bottom_until_climax(const int count) {
  for (int i = 0; i < count; i++) {
    if (__deck.is_empty()) {
      refresh_check();
      if (__deck.is_empty()) {
        break;
      }
    }
    if (__deck.peek_bottom().type() == Card::CLIMAX) {
      break;
    }
    __waiting_room.push_top(__deck.pop_bottom());
    refresh_check();
  }
}

int Player::brainstorm(const int count) {
  int res = 0;
  std::vector<Card> tmp;
  for (int i = 0; i < count; i++) {
    if (__deck.is_empty()) {
      refresh_check();
      if (__deck.is_empty()) {
        break;
      }
    }
    auto card = __deck.pop_top();
    tmp.push_back(card);
    if (card.type() == Card::CLIMAX) {
      res += 1;
    }
    refresh_check();
  }
  __waiting_room.add_cards2top(tmp);
  return res;
}

int Player::take_moka(const int count) {
  int res = 0;
  std::vector<Card> tmp;
  for (int i = 0; i < count; i++) {
    if (__deck.is_empty()) {
      refresh_check();
      if (__deck.is_empty()) {
        break;
      }
    }
    auto card = __deck.pop_top();
    if (card.type() == Card::CLIMAX) {
      __waiting_room.push_top(card);
      res += 1;
    } else {
      tmp.push_back(card);
    }
    refresh_check();
  }
  __deck.add_cards2top(tmp);
  return res;
}

int Player::take_maseki() {
  auto res = stock().size();
  __deck.add_deck2top(__stock);
  __stock.clear();
  __deck.shuffle();
  for (std::size_t i = 0; i < res; i++) {
    __stock.push_top(__deck.pop_top());
  }
  return static_cast<int>(res);
}

void Player::take_koukei() {
  auto stock_size = __stock.size();
  for (std::size_t i = 0; i < stock_size; ++i) {
    __waiting_room.push_top(__stock.pop_top());
  }
  for (std::size_t i = 0; i < stock_size; ++i) {
    if (__deck.is_empty()) {
      refresh_check();
      if (__deck.is_empty()) {
        break;
      }
    }
    __stock.push_top(__deck.pop_top());
    refresh_check();
  }
}

std::vector<Card> Player::get_nonCX_fromWR(const int count) {
  std::vector<Card> res;
  for (int i = 0; i < count; i++) {
    bool found = false;
    for (std::size_t k = 0; k < __waiting_room.size(); k++) {
      auto card = __waiting_room.pop_top();
      if (card.type() != Card::CLIMAX) {
        found = true;
        res.push_back(card);
        break;
      }
      __waiting_room.push_bottom(card);
    }
    if (!found) {
      break;
    }
  }
  return res;
}

} // namespace wssim
