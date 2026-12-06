#ifndef _COORDINATE_H
#define _COORDINATE_H
//=============================================================================================================
typedef struct {
	unsigned int x;
	unsigned int y;
} Coordinate;
//=============================================================================================================
void coordinate_setX(Coordinate *thisCoordinate, unsigned int x);
void coordinate_setY(Coordinate *thisCoordinate, unsigned int y);
//=============================================================================================================
#endif




