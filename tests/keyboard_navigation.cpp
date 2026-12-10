#include "keyboard_navigation.h"
#include <cassert>
#include <cstdint>
#include <vector>

struct KeyState {
  bool fn=false, esc=false, enter=false, backspace=false, tab=false;
  bool up=false, down=false, left=false, right=false;
  std::vector<uint8_t> hid_keys;
  std::vector<char> word;
};

int main() {
  KeyState first, second;
  first.word={'a'}; second.word={'b'};
  assert(keyboard_navigation::signature(first) != keyboard_navigation::signature(second));
  first.word.clear(); second.word.clear();
  first.fn=second.fn=true; first.up=true; second.down=true;
  assert(keyboard_navigation::signature(first) != keyboard_navigation::signature(second));
  assert(keyboard_navigation::step(true,false,false,false,first.word)==-1);
  assert(keyboard_navigation::step(false,true,false,false,first.word)==1);
  assert(keyboard_navigation::step(false,false,false,false,std::vector<char>{';'})==-1);
  assert(keyboard_navigation::step(false,false,false,false,std::vector<char>{'/'})==1);
  assert(keyboard_navigation::select(0,5,-1)==4);
  assert(keyboard_navigation::select(4,5,1)==0);
}
