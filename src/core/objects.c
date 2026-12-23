/* The clean edition: objects, locations and characters ($9A85-$A137).
 * See docs/CLEAN.md and objects.h.
 *
 * Records stay in the memory image (clean/data.h). The object index
 * (OBJECT_INDEX) and most tables are runs of 3-byte entries [key][word]
 * ending with a $FF key. Loops over every object start at the index's
 * first entry (object 0, "you"), except sum_contents, which skips it.
 *
 * The original's quirks are kept, since they decide what the game does:
 * an unknown object id gives the word after the index as its record; a
 * location id >= $50 leaves the caller's pointer as it was; containers
 * that form a cycle make the containment walks loop for ever; a door
 * list runs once before testing for the end of the exits. */

#include "objects.h"

#include "actions.h"
#include "characters.h"
#include "screen.h"
#include "text.h"

/* ---------- other modules ---------- */

/* $71F3: do the two words at name match the phrase at words? */
static bool words_match(uint16_t name, uint16_t words) {
  bool swapped;
  return phrase_matches(words, name, &swapped);
}

/* ---------- tables ---------- */

uint16_t find_entry(uint16_t table, uint8_t key) {
  uint16_t e = table;
  while (mem[e] != key && mem[e] != 0xFF) e = next_entry(e);
  return e;
}

/* ---------- objects, locations, characters ---------- */

uint16_t object_record_addr(uint8_t id) { return entry_word(find_entry(OBJECT_INDEX, id)); }

LocationRecord *location_record(uint8_t loc) {
  if (loc >= LOCATION_COUNT) return NULL;
  return location_at(word_at((uint16_t)(LOCATION_TABLE + 2 * loc)));
}

uint16_t actor_location_addr(void) {
  uint16_t actor = word_at(V_ACTOR_RECORD);
  LocationRecord *l = location_record(object_location(object_at(actor), 0));
  return l ? addr_of(l) : actor;
}

uint8_t object_first_location(uint8_t id) {
  ObjectRecord *o;
  if (id == OBJECT_NONE) return OBJECT_NONE;
  o = object_record(id);
  return o->nlocations == 1 ? object_location(o, 0) : OBJECT_NONE;
}

uint16_t object_action_entry(const ObjectRecord *o, uint8_t action) {
  /* The table follows the locations (an 8-bit offset, as in the original). */
  uint8_t skip = (uint8_t)(o->nlocations + 0x10);
  return find_entry((uint16_t)(addr_of(o) + skip), action);
}

uint16_t find_character(uint8_t id) {
  uint16_t r = CHARACTER_TABLE;
  while (mem[r] != id && mem[r] != CHARACTER_END) r = (uint16_t)(r + sizeof(CharacterRecord));
  return r;
}

void character_set_entry(uint8_t id, uint8_t key) {
  CharacterRecord *ch;
  uint16_t e;
  uint16_t r = find_character(id);
  if (mem[r] == CHARACTER_END) return;
  ch = (CharacterRecord *)&mem[r];
  e = find_entry(LE16(ch->table), key);
  if (entry_key(e) == 0xFF) return;
  SET_LE16(ch->current, entry_word(e));
}

/* ---------- containment, sizes, weights ---------- */

/* $9C8A: walk out from obj through its containers. */
static bool inside_walk(uint8_t obj, uint8_t container, uint8_t *outermost) {
  for (;;) {
    uint16_t e = find_entry(OBJECT_INDEX, obj);
    uint8_t found = entry_key(e); /* obj, or $FF if it is not in the index */
    uint8_t in = object_at(entry_word(e))->container;
    if (in == OBJECT_NONE) {
      if (outermost) *outermost = found;
      return false;
    }
    if (in == container) {
      if (outermost) *outermost = in;
      return true;
    }
    obj = in;
  }
}

bool object_inside(uint8_t obj, uint8_t container, uint8_t *outermost) {
  if (obj == OBJECT_NONE) {
    if (outermost) *outermost = OBJECT_NONE;
    return true;
  }
  return inside_walk(obj, container, outermost);
}

bool object_carried(uint8_t obj) { return object_inside(obj, mem[V_ACTOR], NULL); }

void set_contents_location(uint8_t obj, uint8_t loc) {
  uint16_t e;
  for (e = OBJECT_INDEX; entry_key(e) != 0xFF; e = next_entry(e)) {
    ObjectRecord *o = object_at(entry_word(e));
    if (o->container != obj) continue;
    o->locations[0] = loc;
    if (entry_key(e) == YOU) mem[V_MOVED] = 0;
    set_contents_location(entry_key(e), loc);
  }
}

/* $8E12: the actor (record r, which the look sets to loc again) is now at
 * loc: describe it. */
static void look_at(uint8_t loc, uint16_t r) { move_to(r, loc); }

void object_moved(uint8_t obj, uint8_t loc, uint16_t look_record) {
  mem[V_MOVED] = 1;
  set_contents_location(obj, loc);
  if (mem[V_MOVED]) return; /* you were not inside it */
  if (object_location(object_record(YOU), 0) != 0) {
    uint8_t actor = mem[V_ACTOR];
    uint16_t actor_record = word_at(V_ACTOR_RECORD);
    set_word_at(V_ACTOR_RECORD, object_record_addr(YOU));
    mem[V_ACTOR] = YOU;
    mem[V_LOOK_LOCATION] = loc;
    look_at(loc, look_record);
    note_your_location();
    set_word_at(V_ACTOR_RECORD, actor_record);
    mem[V_ACTOR] = actor;
  }
  mem[V_MOVED] = 0;
}

uint8_t location_room(uint8_t loc, uint16_t fallback) {
  uint16_t e;
  LocationRecord *l = location_record(loc);
  uint8_t room = l ? l->capacity : mem[(uint16_t)(fallback + 1)];
  for (e = OBJECT_INDEX; entry_key(e) != 0xFF; e = next_entry(e)) {
    ObjectRecord *o = object_at(entry_word(e));
    if (o->nlocations != 1 || o->locations[0] != loc) continue;
    if (o->size > room) return 0;
    room = (uint8_t)(room - o->size);
  }
  return room;
}

/* a + b, or $FF if that overflows as a signed byte. */
static bool add_overflows(uint8_t a, uint8_t b) {
  uint8_t s = (uint8_t)(a + b);
  return ((a ^ s) & (b ^ s) & 0x80) != 0;
}

uint8_t sum_contents(uint8_t obj, bool sizes, uint8_t total) {
  uint16_t e;
  /* From the entry after object 0's. */
  for (e = next_entry(OBJECT_INDEX); entry_key(e) != 0xFF; e = next_entry(e)) {
  uint8_t v;
    ObjectRecord *o = object_at(entry_word(e));
    if (o->container != obj) continue;
    v = sizes ? o->size : o->weight;
    if (add_overflows(total, v)) return 0xFF;
    total = (uint8_t)(total + v);
    if (!sizes) total = sum_contents(entry_key(e), false, total);
  }
  return total;
}

uint8_t contents_size(uint8_t obj) { return sum_contents(obj, true, 0); }
uint8_t contents_weight(uint8_t obj) { return sum_contents(obj, false, 0); }

uint8_t empty_object(uint8_t obj) {
  uint16_t e;
  /* The original then compares the containers with what its lookup
   * leaves: the id, or for one that is not an object, $FF, so that
   * everything in nothing is emptied (into what the end of the index
   * names as the container). */
  uint16_t found = find_entry(OBJECT_INDEX, obj);
  uint8_t key = entry_key(found);
  uint8_t to = object_at(entry_word(found))->container;
  for (e = OBJECT_INDEX; entry_key(e) != 0xFF; e = next_entry(e)) {
    ObjectRecord *o = object_at(entry_word(e));
    if (o->container != key) continue;
    if (!(o->attrs & ATTR_LIQUID)) {
      o->container = to;
      continue;
    }
    o->locations[0] = 0;
    o->container = OBJECT_NONE;
    o->attrs &= (uint8_t)~ATTR_VISIBLE;
    print_object_name(o);
    print_message(0xB143, NULL); /* "evaporates" */
  }
  return to;
}

uint8_t object_count(uint8_t obj) {
  uint16_t e;
  uint8_t n = 0;
  for (e = OBJECT_INDEX; entry_key(e) != 0xFF; e = next_entry(e)) {
    ObjectRecord *o = object_at(entry_word(e));
    if (o->container == obj && (o->attrs & ATTR_VISIBLE)) n++;
  }
  return n;
}

/* ---------- seeing ---------- */

/* Attributes that let you see inside: open, or broken. */
#define SEE_INSIDE (ATTR_OPEN | ATTR_BROKEN)

uint8_t opaque_container(const ObjectRecord *o) {
  for (;;) {
    uint8_t in = o->container;
    if (in == OBJECT_NONE) return OBJECT_NONE;
    o = object_record(in);
    if (!(o->attrs & SEE_INSIDE)) return in;
  }
}

bool can_see(const ObjectRecord *viewer, uint8_t obj, const ObjectRecord *o) {
  uint8_t around_viewer;
  uint8_t around_obj;
  uint8_t here;
  unsigned n;
  unsigned i;
  if (!(o->attrs & ATTR_VISIBLE)) return false;
  around_viewer = opaque_container(viewer);
  if (around_viewer == obj) return true; /* the viewer is inside it */
  around_obj = opaque_container(o);
  if (around_obj != around_viewer) return false;
  if (around_obj != OBJECT_NONE) return true; /* in the same closed container */
  /* Both in the open: is it at the viewer's location? (A count of 0 is
   * taken as 256, as by the original's DJNZ.) */
  here = object_location(viewer, 0);
  n = o->nlocations ? o->nlocations : 256;
  for (i = 0; i < n; i++)
    if (object_location(o, i) == here) return true;
  return false;
}

bool actor_can_see(uint8_t obj, const ObjectRecord *o) {
  return can_see(object_at(word_at(V_ACTOR_RECORD)), obj, o);
}

uint8_t match_object(uint16_t *entry, uint16_t words) {
  uint8_t kind = mem[V_MATCH_KIND];
  uint16_t e = *entry;
  /* A search that has ended stays ended. (The original's bug steps past
   * the end of the index and reads the records after it as entries:
   * objects that do not exist, $FF among them, which lead to crashes.)
   * Searches start before the first entry, never on an $FF. */
  if (entry_key(e) == 0xFF && !original_bugs) return 0xFF;
  for (;;) {
  ObjectRecord *o;
    e = next_entry(e);
    if (entry_key(e) == 0xFF) break;
    o = object_at(entry_word(e));
    if (kind != 2) {
      bool character = (o->attrs & (ATTR_ANIMATE | ATTR_BROKEN)) == ATTR_ANIMATE;
      if (character != kind) continue;
    }
    if (!words_match((uint16_t)(addr_of(o) + 8), words)) continue;
    if (mem[V_MATCH_UNSEEN] || actor_can_see(entry_key(e), o)) break;
  }
  *entry = e;
  return entry_key(e);
}

/* ---------- exits ---------- */

/* Exits are entries [direction][door][destination] from +$0A of the
 * location record; these return the record + 7, so that next_entry gives
 * the first. */
uint16_t actor_exits(void) { return (uint16_t)(actor_location_addr() + 7); }

uint16_t location_exits(uint8_t loc, uint16_t fallback) {
  LocationRecord *l = location_record(loc);
  return (uint16_t)((l ? addr_of(l) : fallback) + 7);
}

bool find_exit_direction(uint8_t dir, uint16_t *exit) {
  uint16_t e = actor_exits();
  for (;;) {
    e = next_entry(e);
    if (mem[e] == 0xFF) break;
    if (mem[(uint16_t)(e + 2)] != 0 && mem[e] == dir) break;
  }
  *exit = e;
  return mem[e] != 0xFF;
}

/* The actor's first exit whose byte at offset is v. */
static bool find_exit_by(unsigned offset, uint8_t v, uint16_t *exit) {
  uint16_t e = actor_exits();
  for (;;) {
    e = next_entry(e);
    if (mem[e] == 0xFF) break;
    if (mem[(uint16_t)(e + offset)] == v) break;
  }
  *exit = e;
  return mem[e] != 0xFF;
}

bool find_exit_door(uint8_t door, uint16_t *exit) { return find_exit_by(1, door, exit); }
bool find_exit_to(uint8_t dest, uint16_t *exit) { return find_exit_by(2, dest, exit); }

uint8_t match_exit(uint16_t *exit, uint16_t words) {
  uint16_t e = *exit;
  uint8_t dest = 0xFF;
  if (mem[e] == 0xFF && !original_bugs) return 0xFF; /* ended: as match_object */
  for (;;) {
  LocationRecord *l;
  uint16_t name;
    e = next_entry(e);
    if (mem[e] == 0xFF) break;
    l = location_record(mem[(uint16_t)(e + 2)]);
    /* A destination out of range: the original looks at the exit itself. */
    name = (uint16_t)((l ? addr_of(l) : e) + 2);
    if (words_match(name, words)) {
      dest = mem[(uint16_t)(e + 2)];
      break;
    }
  }
  *exit = e;
  return dest;
}

uint16_t next_open_exit(uint16_t exit) {
  for (;;) {
    exit = next_entry(exit);
    if (mem[exit] == 0xFF) return exit;
    if (mem[(uint16_t)(exit + 1)] == 0 && mem[exit] != 0) return exit;
  }
}

uint16_t table_word(uint16_t table, uint8_t n) { return word_at((uint16_t)(table + 2 * (n & 0x7F))); }

uint16_t direction_word(uint8_t dir) { return table_word(DIRECTION_WORDS, dir); }

/* ---------- printing ---------- */


void print_name(uint16_t addr) {
  uint16_t noun = word_at(addr);
  if (mem[V_NOUN_ONLY] == 0) {
    print_article(noun);
    print_token(word_at((uint16_t)(addr + 2)));
    print_token(word_at((uint16_t)(addr + 4)));
  }
  if (noun != 0) print_noun_token(noun);
}

void print_object_name(const ObjectRecord *o) { print_name((uint16_t)(addr_of(o) + 8)); }

uint16_t contains_phrase(const ObjectRecord *o) {
  /* Bits 4-7 of kind, times 4 (RLCA twice, AND $3C). */
  uint8_t k = (uint8_t)(o->kind << 2 | o->kind >> 6) & 0x3C;
  return (uint16_t)(CONTAINS_PHRASES + k);
}

void mention_object(uint8_t obj, uint8_t old_location, uint16_t msg) {
  uint8_t loc;
  uint16_t name;
  if (obj == OBJECT_NONE || obj == YOU) return;
  if (mem[V_DARK] == 2) return;
  loc = object_first_location(obj);
  if (loc == old_location || loc != mem[V_YOUR_LOCATION]) return;
  if (mem[V_MOVED] == 0) return;
  mem[V_OUTPUT_ON] = 1;
  name = (uint16_t)(object_record_addr(obj) + 8);
  print_message(msg, &name);
}

bool note_your_location(void) {
  bool dark;
  mem[V_YOUR_LOCATION] = object_first_location(YOU);
  dark = player_in_dark();
  mem[V_DARK] = dark;
  return dark;
}

bool actor_is_object(void) {
  uint8_t actor = mem[V_ACTOR], obj1 = mem[V_OBJECT1], obj2 = mem[V_OBJECT2];
  if (obj1 == OBJECT_NONE) return false;
  if (mem[V_OBJECT1_PLURAL] == 0) {
    if (actor == obj1) return true;
    if (obj2 == obj1) return true; /* sic: the original compares the second object with the first */
  }
  if (mem[V_OBJECT2_PLURAL] != 0) return false;
  return obj2 == actor;
}

bool output_check(void) {
  uint8_t doing = mem[V_DOING];
  if (doing == 1) return true;
  mem[V_DONE] = (uint8_t)(doing + 1);
  return false;
}

void finish_action(void) {
  if (mem[V_DOING] == 1) {
    describe_action();
  } else {
    mem[V_DONE] = 0;
  }
}

/* ---------- lists of objects ---------- */

#define TOP_INDENT 4

bool list_inside(uint8_t obj) {
  ObjectRecord *o = object_record(obj);
  uint8_t n;
  if (!(o->attrs & SEE_INSIDE) || (n = object_count(obj)) == 0) {
    print_newline();
    return false;
  }
  if (o->attrs & ATTR_ANIMATE) {
    uint16_t who = (uint16_t)(obj << 8); /* the character, for "is"/"are" */
    print_message(0xADF9, &who);         /* "<A> is carrying" */
  } else {
  uint16_t args[2];
    print_message(contains_phrase(o), NULL);
    args[0] = NAME_WORD(o, 0) & 0x0FFF, args[1] = n == 1 ? 0x039B : 0x0065; /* its noun; "is" / "are" */
    print_message(0xAFE0, args); /* "<...> there <...>" */
  }
  return true;
}

uint8_t list_objects(uint8_t container, uint8_t loc, uint8_t indent) {
  uint16_t e;
  uint8_t count = 0;
  uint8_t old_indent = mem[V_INDENT];
  mem[V_INDENT] = indent;
  for (e = OBJECT_INDEX; entry_key(e) != 0xFF; e = next_entry(e)) {
  bool actor;
    ObjectRecord *o = object_at(entry_word(e));
    uint8_t id = entry_key(e);
    if (o->container != container) continue;
    /* Lying loose: only things in one location. Then at loc (as its
     * first location, or its second if it is in more than one; a count
     * of 0 counts as more). */
    if (container == OBJECT_NONE && o->nlocations != 1) continue;
    if (o->locations[0] != loc && (o->nlocations == 1 || o->locations[1] != loc)) continue;
    actor = id == mem[V_ACTOR];
    if (actor && indent == TOP_INDENT) continue;
    if (!actor_can_see(id, o)) continue;
    count++;
    mem[V_CAPITAL] = 0;
    mem[V_NOUN_ONLY] = 0;
    print_object_name(o);
    if (actor) {
      print_newline();
      continue;
    }
    print_char('.');
    if (!list_inside(id)) continue;
    count = (uint8_t)(count + list_objects(id, loc, (uint8_t)(indent + 2)));
  }
  mem[V_INDENT] = old_indent;
  return count;
}

uint8_t list_contents(uint8_t container, uint8_t loc) {
  uint8_t n = list_objects(container, loc, TOP_INDENT);
  if (n == 0) print_message(0xB33B, NULL); /* "nothing" */
  return n;
}

void list_you_see(void) {
  print_message(0xB003, NULL); /* "You see :" */
  list_contents(OBJECT_NONE, object_location(object_at(word_at(V_ACTOR_RECORD)), 0));
}

void list_doors(uint8_t loc, uint16_t fallback) {
  /* The first exit is looked at before the test for the end. */
  uint16_t e = next_entry(location_exits(loc, fallback));
  do {
    uint8_t door = mem[(uint16_t)(e + 1)];
    if (door != 0) {
      ObjectRecord *d = object_record(door);
      if (d->attrs & ATTR_VISIBLE) {
        uint16_t name = (uint16_t)(addr_of(d) + 8); /* the door's name, for the last message */
        uint8_t dir = mem[e];
        uint16_t word = direction_word(dir);
        if (dir < DIR_UP) print_message(0xAE17, NULL); /* "to the" */
        else if (dir == DIR_UP) word = 0x07B5;
        else word = 0x082B;
        print_token(word);
        print_message(0xB013, &name); /* "there is <door>" */
      }
    }
    e = next_entry(e);
  } while (mem[e] != 0xFF);
}
