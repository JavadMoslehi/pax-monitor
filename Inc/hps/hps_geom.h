#ifndef HPS_GEOM_H
#define HPS_GEOM_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    unsigned int x;
    unsigned int y;
} Coordinate;

static inline void coordinate_setX(Coordinate *c, unsigned int x) { if (c) c->x = x; }
static inline void coordinate_setY(Coordinate *c, unsigned int y) { if (c) c->y = y; }
static inline unsigned int coordinate_getX(const Coordinate *c) { return c ? c->x : 0u; }
static inline unsigned int coordinate_getY(const Coordinate *c) { return c ? c->y : 0u; }

#ifdef __cplusplus
}
#endif

#endif /* HPS_GEOM_H */
