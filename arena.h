#ifndef ARENA_H_
#define ARENA_H_

#define ARENA_DEFAULT_RESERVE 1024

darr_dynarr_make(char, Region);
darr_dynarr_make(Region, Arena);

VMT_DEF void region_make(Arena *arena, u64 reserve);
VMT_DEF void *region_alloc(Region *region, u64 reserve);

VMT_DEF void *arena_alloc(Arena *arena, u64 reserve);
VMT_DEF void arena_free(Arena *arena);

#endif /* ARENA_H_ */

#ifdef ARENA_IMPLEMENTATION

VMT_DEF void region_make(Arena *arena, u64 reserve) {
  Region region = {0};
  region.reserved = ARENA_DEFAULT_RESERVE;
  if (reserve > region.reserved) region.reserved = reserve;
  region.array = malloc(region.reserved);
  darr_dynarr_insert(arena, region);
}

VMT_DEF void *region_alloc(Region *region, u64 reserve) {
  void *result;
  assert(region->count + reserve <= region->reserved && "unreachable");
  assert(region->array != NULL);
  result = region->array + region->count;
  region->count += reserve;
  return result;
}

VMT_DEF void *arena_alloc(Arena *arena, u64 reserve) {
  u64 i;
  Region *region;
  for (i = 0; i < arena->count; i++) {
    region = arena->array + i;
    if (region->count + reserve > region->reserved) continue;
    return region_alloc(region, reserve);
  }
  region_make(arena, reserve);
  region = arena->array + i;
  return region_alloc(region, reserve);
}

VMT_DEF void arena_free(Arena *arena) {
  u64 i;
  Region region;
  for (i = 0; i < arena->count; i++) {
    region = arena->array[i];
    if (region.array) free(region.array);
  }
  if (arena->array) free(arena->array);
  arena->count = 0;
}

#endif /* ARENA_IMPLEMENTATION */
