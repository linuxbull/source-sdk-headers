#pragma once

struct datamap_t;

#define DECLARE_DATADESC() virtual datamap_t *GetDataDescMap(void);

struct datamap_t;
struct typedescription_t;

enum {
  TD_OFFSET_NORMAL = 0,
  TD_OFFSET_PACKED = 1,

  // Must be last
  TD_OFFSET_COUNT,
};
