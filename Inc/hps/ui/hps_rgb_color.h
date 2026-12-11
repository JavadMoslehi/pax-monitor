#ifndef _RGB_COLOR_H
#define _RGB_COLOR_H

#include "hps/enum/traits.h"
/* ================================================================================================================================= */
#include "hps/base/hps_stddef.h"
/* ================================================================================================================================= */
typedef enum {
	/* ==============================================Basic color============================================================= */
	RGB_COLOR_BLACK = (unsigned int)0x000000,/* (0,0,0) */
	RGB_COLOR_WHITE = (unsigned int)0xFFFFFF,/* (255,255,255) */
	RGB_COLOR_RED = (unsigned int)0xFF0000,/* (255,0,0) */
	RGB_COLOR_LIME = (unsigned int)0x00FF00,/* (0,255,0) */
	RGB_COLOR_BLUE = (unsigned int)0x0000FF,/* (0, 0, 255) */
	RGB_COLOR_YELLOW = (unsigned int)0xFFFF00,/* (255, 255, 0) */
	RGB_COLOR_CYAN = (unsigned int)0x00FFFF,/* (0, 255, 255) */
	RGB_COLOR_AQUA = (unsigned int)0x00FFFF,/* (0, 255, 255) */
	RGB_COLOR_MAGENTA = (unsigned int)0xFF00FF,/* (255, 0, 255) */
	RGB_COLOR_FUCHSIA = (unsigned int)0xFF00FF,/* (255, 0, 255) */
	RGB_COLOR_SILVER = (unsigned int)0xC0C0C0,/* (192, 192, 192) */
	RGB_COLOR_GRAY = (unsigned int)0x808080,/* (128, 128, 128) */
	RGB_COLOR_MAROON = (unsigned int)0x800000,/* (128, 0, 0) */
	RGB_COLOR_OLIVE = (unsigned int)0x808000,/* (128, 128, 0) */
	RGB_COLOR_GREEN = (unsigned int)0x008000,/* (0, 128, 0) */
	RGB_COLOR_PURPLE = (unsigned int)0x800080,/* (128, 0, 128) */
	RGB_COLOR_TEAL = (unsigned int)0x008080,/* (0, 128, 128) */
	RGB_COLOR_NAVY = (unsigned int)0x000080,/* (0, 0, 128) */
	/* ==============================================Basic color============================================================= */
	
	RGB_COLOR_DARK_RED = (unsigned int)0x8B0000,/* (139, 0, 0) */
	RGB_COLOR_BROWN = (unsigned int)0xA52A2A,/* (165, 42, 42) */
	RGB_COLOR_FIRE_BRICK = (unsigned int)0xB22222,/* (178, 34, 34) */
	RGB_COLOR_CRIMSON = (unsigned int)0xDC143C,/* (220, 20, 60) */
	
	RGB_COLOR_TOMATO = (unsigned int)0xFF6347,/* (255, 99, 71) */
	RGB_COLOR_CORAL = (unsigned int)0xFF7F50,/* (255, 127, 80) */
	RGB_COLOR_INDIAN_RED = (unsigned int)0xCD5C5C,/* (205, 92, 92) */
	RGB_COLOR_LIGHT_CORAL = (unsigned int)0xF08080,/* (240, 128, 128) */
	RGB_COLOR_DARK_SALMON = (unsigned int)0xE9967A,/* (233, 150, 122) */
	RGB_COLOR_SALMON = (unsigned int)0xFA8072,/* (250, 128, 114) */
	RGB_COLOR_LIGHT_SALMON = (unsigned int)0xFFA07A,/* (255, 160, 122) */
	RGB_COLOR_ORANGE_RED = (unsigned int)0xFF4500,/* (255, 69, 0) */
	RGB_COLOR_DARK_ORANGE = (unsigned int)0xFF8C00,/* (255, 140, 0) */
	RGB_COLOR_ORANGE = (unsigned int)0xFFA500,/* (255, 165, 0) */
	RGB_COLOR_GOLD = (unsigned int)0xFFD700,/* (255, 215, 0) */
	RGB_COLOR_DARK_GOLDEN_ROD = (unsigned int)0xB8860B,/* (184, 134, 11) */
	RGB_COLOR_GOLDEN_ROD = (unsigned int)0xDAA520,/* (218, 165, 32) */
	RGB_COLOR_PALE_GOLDEN_ROD = (unsigned int)0xEEE8AA,/* (238, 232, 170) */
	RGB_COLOR_DARK_KHAKI = (unsigned int)0xBDB76B,/* (189, 183, 107) */
	RGB_COLOR_KHAKI = (unsigned int)0xF0E68C,/* (240, 230, 140) */
	RGB_COLOR_YELLOW_GREEN = (unsigned int)0x9ACD32,/* (154, 205, 50) */
	RGB_COLOR_DARK_OLIVE_GREEN = (unsigned int)0x556B2F,/* (85, 107, 47) */
	RGB_COLOR_OLIVE_DRAB = (unsigned int)0x6B8E23,/* (107, 142, 35) */
	RGB_COLOR_LAWN_GREEN = (unsigned int)0x7CFC00,/* (124, 252, 0) */
	RGB_COLOR_CHARTREUSE = (unsigned int)0x7FFF00,/* (127, 255, 0) */
	RGB_COLOR_GREEN_YELLOW = (unsigned int)0xADFF2F,/* (173, 255, 47) */
	RGB_COLOR_DARK_GREEN = (unsigned int)0x006400,/* (0, 100, 0) */
	
	RGB_COLOR_FOREST_GREEN = (unsigned int)0x228B22,/* (34, 139, 34) */
	RGB_COLOR_LIGHT_GREEN = (unsigned int)0x90EE90,/* (144, 238, 144) */
	RGB_COLOR_PALE_GREEN = (unsigned int)0x98FB98,/* (152, 251, 152) */
	RGB_COLOR_DARK_SEA_GREEN = (unsigned int)0x8FBC8F,/* (143, 188, 143) */
	RGB_COLOR_MEDIUM_SPRING_GREEN = (unsigned int)0x00FA9A,/* (0, 250, 154) */
	RGB_COLOR_SPRING_GREEN = (unsigned int)0x00FF7F,/* (0, 255, 127) */
	RGB_COLOR_SEA_GREEN = (unsigned int)0x2E8B57,/* (46, 139, 87) */
	RGB_COLOR_MEDIUM_AQUA_MARINE = (unsigned int)0x66CDAA,/* (102, 205, 170) */
	RGB_COLOR_MEDIUM_SEA_GREEN = (unsigned int)0x3CB371,/* (60, 179, 113) */
	RGB_COLOR_LIGHT_SEA_GREEN = (unsigned int)0x20B2AA,/* (32, 178, 170) */
	RGB_COLOR_DARK_SLATE_GRAY = (unsigned int)0x2F4F4F,/* (47, 79, 79) */
	
	RGB_COLOR_DARK_CYAN = (unsigned int)0x008B8B,/* (0, 139, 139) */
	
	
	RGB_COLOR_LIGHT_CYAN = (unsigned int)0xE0FFFF,/* (224, 255, 255) */
	RGB_COLOR_DARK_TURQUOISE = (unsigned int)0x00CED1,/* (0, 206, 209) */
	RGB_COLOR_TURQUOISE = (unsigned int)0x40E0D0,/* (64, 224, 208) */
	RGB_COLOR_MEDIUM_TURQUOISE = (unsigned int)0x48D1CC,/* (72, 209, 204) */
	RGB_COLOR_PALE_TURQUOISE = (unsigned int)0xAFEEEE,/* (175, 238, 238) */
	RGB_COLOR_AQUA_MARINE = (unsigned int)0x7FFFD4,/* (127, 255, 212) */
	RGB_COLOR_POWDER_BLUE = (unsigned int)0xB0E0E6,/* (176, 224, 230) */
	RGB_COLOR_CADET_BLUE = (unsigned int)0x5F9EA0,/* (95, 158, 160) */
	RGB_COLOR_STEEL_BLUE = (unsigned int)0x4682B4,/* (70, 130, 180) */
	RGB_COLOR_CORN_FLOWER_BLUE = (unsigned int)0x6495ED,/* (100, 149, 237) */
	RGB_COLOR_DEEP_SKY_BLUE = (unsigned int)0x00BFFF,/* (0, 191, 255) */
	RGB_COLOR_DODGER_BLUE = (unsigned int)0x1E90FF,/* (30, 144, 255) */
	RGB_COLOR_LIGHT_BLUE = (unsigned int)0xADD8E6,/* (173, 216, 230) */
	RGB_COLOR_SKY_BLUE = (unsigned int)0x87CEEB,/* (135, 206, 235) */
	RGB_COLOR_LIGHT_SKY_BLUE = (unsigned int)0x87CEFA,/* (135, 206, 250) */
	RGB_COLOR_MIDNIGHT_BLUE = (unsigned int)0x191970,/* (25, 25, 112) */
	RGB_COLOR_DARK_BLUE = (unsigned int)0x00008B/*0x000099*/,/* (0, 0, 139) */
	RGB_COLOR_MEDIUM_BLUE = (unsigned int)0x0000CD,/* (0, 0, 205) */
	RGB_COLOR_ROYAL_BLUE = (unsigned int)0x4169E1,/* (65, 105, 225) */
	RGB_COLOR_BLUE_VIOLET = (unsigned int)0x8A2BE2,/* (138, 43, 226) */
	RGB_COLOR_INDIGO = (unsigned int)0x4B0082,/* (75, 0, 130) */
	RGB_COLOR_DARK_SLATE_BLUE = (unsigned int)0x483D8B,/* (72, 61, 139) */
	RGB_COLOR_SLATE_BLUE = (unsigned int)0x6A5ACD,/* (106, 90, 205) */
	RGB_COLOR_MEDIUM_SLATE_BLUE = (unsigned int)0x7B68EE,/* (123, 104, 238) */
	RGB_COLOR_MEDIUM_PURPLE = (unsigned int)0x9370DB,/* (147, 112, 219) */
	RGB_COLOR_DARK_MAGENTA = (unsigned int)0x8B008B,/* (139, 0, 139) */
	RGB_COLOR_DARK_VIOLET = (unsigned int)0x9400D3,/* (148, 0, 211) */
	RGB_COLOR_DARK_ORCHID = (unsigned int)0x9932CC,/* (153, 50, 204) */
	RGB_COLOR_MEDIUM_ORCHID = (unsigned int)0xBA55D3,/* (186, 85, 211) */
	RGB_COLOR_THISTLE = (unsigned int)0xD8BFD8,/* (216, 191, 216) */
	RGB_COLOR_PLUM = (unsigned int)0xDDA0DD,/* (221, 160, 221) */
	RGB_COLOR_VIOLET = (unsigned int)0xEE82EE,/* (238, 130, 238) */
	RGB_COLOR_ORCHID = (unsigned int)0xDA70D6,/* (218, 112, 214) */
	RGB_COLOR_MEDIUM_VIOLET_RED = (unsigned int)0xC71585,/* (199, 21, 133) */
	RGB_COLOR_PALE_VIOLET_RED = (unsigned int)0xDB7093,/* (219, 112, 147) */
	RGB_COLOR_DEEP_PINK = (unsigned int)0xFF1493,/* (255, 20, 147) */
	RGB_COLOR_HOT_PINK = (unsigned int)0xFF69B4,/* (255, 105, 180) */
	RGB_COLOR_LIGHT_PINK = (unsigned int)0xFFB6C1,/* (255, 182, 193) */
	RGB_COLOR_PINK = (unsigned int)0xFFC0CB,/* (255, 192, 203) */
	RGB_COLOR_ANTIQUE_WHITE = (unsigned int)0xFAEBD7,/* (250, 235, 215) */
	RGB_COLOR_BEIGE = (unsigned int)0xF5F5DC,/* (245, 245, 220) */
	RGB_COLOR_BISQUE = (unsigned int)0xFFE4C4,/* (255, 228, 196) */
	RGB_COLOR_BLANCHED_ALMOND = (unsigned int)0xFFEBCD,/* (255, 235, 205) */
	RGB_COLOR_WHEAT = (unsigned int)0xF5DEB3,/* (245, 222, 179) */
	RGB_COLOR_CORN_SILK = (unsigned int)0xFFF8DC,/* (255, 248, 220) */
	RGB_COLOR_LEMON_CHIFFON = (unsigned int)0xFFFACD,/* (255, 250, 205) */
	RGB_COLOR_LIGHT_GOLDEN_ROD_YELLOW = (unsigned int)0xFAFAD2,/* (250, 250, 210) */
	RGB_COLOR_LIGHT_YELLOW = (unsigned int)0xFFFFE0,/* (255, 255, 224) */
	RGB_COLOR_SADDLE_BROWN = (unsigned int)0x8B4513,/* (139, 69, 19) */
	RGB_COLOR_SIENNA = (unsigned int)0xA0522D,/* (160, 82, 45) */
	RGB_COLOR_CHOCOLATE = (unsigned int)0xD2691E,/* (210, 105, 30) */
	RGB_COLOR_PERU = (unsigned int)0xCD853F,/* (205, 133, 63) */
	RGB_COLOR_SANDY_BROWN = (unsigned int)0xF4A460,/* (244, 164, 96) */
	RGB_COLOR_BURLY_WOOD = (unsigned int)0xDEB887,/* (222, 184, 135) */
	RGB_COLOR_TAN = (unsigned int)0xD2B48C,/* (210, 180, 140) */
	RGB_COLOR_ROSY_BROWN = (unsigned int)0xBC8F8F,/* (188, 143, 143) */
	RGB_COLOR_MOCCASIN = (unsigned int)0xFFE4B5,/* (255, 228, 181) */
	RGB_COLOR_NAVAJO_WHITE = (unsigned int)0xFFDEAD,/* (255, 222, 173) */
	RGB_COLOR_PEACH_PUFF = (unsigned int)0xFFDAB9,/* (255, 218, 185) */
	RGB_COLOR_MISTY_ROSE = (unsigned int)0xFFE4E1,/* (255, 228, 225) */
	RGB_COLOR_LAVENDAR_BLUSH = (unsigned int)0xFFF0F5,/* (255, 240, 245) */
	RGB_COLOR_LINEN = (unsigned int)0xFAF0E6,/* (250, 240, 230) */
	RGB_COLOR_OLD_LACE = (unsigned int)0xFDF5E6,/* (253, 245, 230) */
	RGB_COLOR_PAPAYA_WHIP = (unsigned int)0xFFEFD5,/* (255, 239, 213) */
	RGB_COLOR_SEA_SHELL = (unsigned int)0xFFF5EE,/* (255, 245, 238) */
	RGB_COLOR_MINT_CREAM = (unsigned int)0xF5FFFA,/* (245, 255, 250) */
	RGB_COLOR_SLATE_GRAY = (unsigned int)0x708090,/* (112, 128, 144) */
	RGB_COLOR_LIGHT_SLATE_GRAY = (unsigned int)0x778899,/* (119, 136, 153) */
	RGB_COLOR_LIGHT_STEEL_BLUE = (unsigned int)0xB0C4DE,/* (176, 196, 222) */
	RGB_COLOR_LAVENDER = (unsigned int)0xE6E6FA,/* (230, 230, 250) */
	RGB_COLOR_FLORAL_WHITE = (unsigned int)0xFFFAF0,/* (255, 250, 240) */
	RGB_COLOR_ALICE_BLUE = (unsigned int)0xF0F8FF,/* (240, 248, 255) */
	RGB_COLOR_GHOST_WHITE = (unsigned int)0xF8F8FF,/* (248, 248, 255) */
	RGB_COLOR_HONEYDEW = (unsigned int)0xF0FFF0,/* (240, 255, 240) */
	RGB_COLOR_IVORY = (unsigned int)0xFFFFF0,/* (255, 255, 240) */
	RGB_COLOR_AZURE = (unsigned int)0xF0FFFF,/* (240, 255, 255) */
	RGB_COLOR_SNOW = (unsigned int)0xFFFAFA,/* (255, 250, 250) */
	RGB_COLOR_DIM_GRAY = (unsigned int)0x696969,/* (105, 105, 105) */
	RGB_COLOR_DIM_GREY = (unsigned int)0x696969,/* (105, 105, 105) */
	RGB_COLOR_GREY = (unsigned int)0x808080,/* (128, 128, 128) */
	RGB_COLOR_DARK_GRAY = (unsigned int)0xA9A9A9,/* (169, 169, 169) */
	RGB_COLOR_DARK_GREY = (unsigned int)0xA9A9A9,/* (169, 169, 169) */
	RGB_COLOR_LIGHT_GRAY = (unsigned int)0xD3D3D3,/* (211, 211, 211) */
	RGB_COLOR_LIGHT_GREY = (unsigned int)0xD3D3D3,/* (211, 211, 211) */
	RGB_COLOR_GAINSBORO = (unsigned int)0xDCDCDC,/* (220, 220, 220) */
	RGB_COLOR_WHITE_SMOKE = (unsigned int)0xF5F5F5,/* (245, 245, 245) */
	/* ----------------------------------------------------------------------------------------------------------------------------- */
	RGB_COLOR_BADEMJANI= (unsigned int)0x802080/* (128, 32, 128) */
} RgbColor;

#define RGB_COLOR_ITEMS(item_) \
    item_(RGB_COLOR_BLACK, "RGB_COLOR_BLACK") \
    item_(RGB_COLOR_WHITE, "RGB_COLOR_WHITE") \
    item_(RGB_COLOR_RED, "RGB_COLOR_RED") \
    item_(RGB_COLOR_LIME, "RGB_COLOR_LIME") \
    item_(RGB_COLOR_BLUE, "RGB_COLOR_BLUE") \
    item_(RGB_COLOR_YELLOW, "RGB_COLOR_YELLOW") \
    item_(RGB_COLOR_CYAN, "RGB_COLOR_CYAN") \
    item_(RGB_COLOR_AQUA, "RGB_COLOR_AQUA") \
    item_(RGB_COLOR_MAGENTA, "RGB_COLOR_MAGENTA") \
    item_(RGB_COLOR_FUCHSIA, "RGB_COLOR_FUCHSIA") \
    item_(RGB_COLOR_SILVER, "RGB_COLOR_SILVER") \
    item_(RGB_COLOR_GRAY, "RGB_COLOR_GRAY") \
    item_(RGB_COLOR_MAROON, "RGB_COLOR_MAROON") \
    item_(RGB_COLOR_OLIVE, "RGB_COLOR_OLIVE") \
    item_(RGB_COLOR_GREEN, "RGB_COLOR_GREEN") \
    item_(RGB_COLOR_PURPLE, "RGB_COLOR_PURPLE") \
    item_(RGB_COLOR_TEAL, "RGB_COLOR_TEAL") \
    item_(RGB_COLOR_NAVY, "RGB_COLOR_NAVY") \
    item_(RGB_COLOR_DARK_RED, "RGB_COLOR_DARK_RED") \
    item_(RGB_COLOR_BROWN, "RGB_COLOR_BROWN") \
    item_(RGB_COLOR_FIRE_BRICK, "RGB_COLOR_FIRE_BRICK") \
    item_(RGB_COLOR_CRIMSON, "RGB_COLOR_CRIMSON") \
    item_(RGB_COLOR_TOMATO, "RGB_COLOR_TOMATO") \
    item_(RGB_COLOR_CORAL, "RGB_COLOR_CORAL") \
    item_(RGB_COLOR_INDIAN_RED, "RGB_COLOR_INDIAN_RED") \
    item_(RGB_COLOR_LIGHT_CORAL, "RGB_COLOR_LIGHT_CORAL") \
    item_(RGB_COLOR_DARK_SALMON, "RGB_COLOR_DARK_SALMON") \
    item_(RGB_COLOR_SALMON, "RGB_COLOR_SALMON") \
    item_(RGB_COLOR_LIGHT_SALMON, "RGB_COLOR_LIGHT_SALMON") \
    item_(RGB_COLOR_ORANGE_RED, "RGB_COLOR_ORANGE_RED") \
    item_(RGB_COLOR_DARK_ORANGE, "RGB_COLOR_DARK_ORANGE") \
    item_(RGB_COLOR_ORANGE, "RGB_COLOR_ORANGE") \
    item_(RGB_COLOR_GOLD, "RGB_COLOR_GOLD") \
    item_(RGB_COLOR_DARK_GOLDEN_ROD, "RGB_COLOR_DARK_GOLDEN_ROD") \
    item_(RGB_COLOR_GOLDEN_ROD, "RGB_COLOR_GOLDEN_ROD") \
    item_(RGB_COLOR_PALE_GOLDEN_ROD, "RGB_COLOR_PALE_GOLDEN_ROD") \
    item_(RGB_COLOR_DARK_KHAKI, "RGB_COLOR_DARK_KHAKI") \
    item_(RGB_COLOR_KHAKI, "RGB_COLOR_KHAKI") \
    item_(RGB_COLOR_YELLOW_GREEN, "RGB_COLOR_YELLOW_GREEN") \
    item_(RGB_COLOR_DARK_OLIVE_GREEN, "RGB_COLOR_DARK_OLIVE_GREEN") \
    item_(RGB_COLOR_OLIVE_DRAB, "RGB_COLOR_OLIVE_DRAB") \
    item_(RGB_COLOR_LAWN_GREEN, "RGB_COLOR_LAWN_GREEN") \
    item_(RGB_COLOR_CHARTREUSE, "RGB_COLOR_CHARTREUSE") \
    item_(RGB_COLOR_GREEN_YELLOW, "RGB_COLOR_GREEN_YELLOW") \
    item_(RGB_COLOR_DARK_GREEN, "RGB_COLOR_DARK_GREEN") \
    item_(RGB_COLOR_FOREST_GREEN, "RGB_COLOR_FOREST_GREEN") \
    item_(RGB_COLOR_LIGHT_GREEN, "RGB_COLOR_LIGHT_GREEN") \
    item_(RGB_COLOR_PALE_GREEN, "RGB_COLOR_PALE_GREEN") \
    item_(RGB_COLOR_DARK_SEA_GREEN, "RGB_COLOR_DARK_SEA_GREEN") \
    item_(RGB_COLOR_MEDIUM_SPRING_GREEN, "RGB_COLOR_MEDIUM_SPRING_GREEN") \
    item_(RGB_COLOR_SPRING_GREEN, "RGB_COLOR_SPRING_GREEN") \
    item_(RGB_COLOR_SEA_GREEN, "RGB_COLOR_SEA_GREEN") \
    item_(RGB_COLOR_MEDIUM_AQUA_MARINE, "RGB_COLOR_MEDIUM_AQUA_MARINE") \
    item_(RGB_COLOR_MEDIUM_SEA_GREEN, "RGB_COLOR_MEDIUM_SEA_GREEN") \
    item_(RGB_COLOR_LIGHT_SEA_GREEN, "RGB_COLOR_LIGHT_SEA_GREEN") \
    item_(RGB_COLOR_DARK_SLATE_GRAY, "RGB_COLOR_DARK_SLATE_GRAY") \
    item_(RGB_COLOR_DARK_CYAN, "RGB_COLOR_DARK_CYAN") \
    item_(RGB_COLOR_LIGHT_CYAN, "RGB_COLOR_LIGHT_CYAN") \
    item_(RGB_COLOR_DARK_TURQUOISE, "RGB_COLOR_DARK_TURQUOISE") \
    item_(RGB_COLOR_TURQUOISE, "RGB_COLOR_TURQUOISE") \
    item_(RGB_COLOR_MEDIUM_TURQUOISE, "RGB_COLOR_MEDIUM_TURQUOISE") \
    item_(RGB_COLOR_PALE_TURQUOISE, "RGB_COLOR_PALE_TURQUOISE") \
    item_(RGB_COLOR_AQUA_MARINE, "RGB_COLOR_AQUA_MARINE") \
    item_(RGB_COLOR_POWDER_BLUE, "RGB_COLOR_POWDER_BLUE") \
    item_(RGB_COLOR_CADET_BLUE, "RGB_COLOR_CADET_BLUE") \
    item_(RGB_COLOR_STEEL_BLUE, "RGB_COLOR_STEEL_BLUE") \
    item_(RGB_COLOR_CORN_FLOWER_BLUE, "RGB_COLOR_CORN_FLOWER_BLUE") \
    item_(RGB_COLOR_DEEP_SKY_BLUE, "RGB_COLOR_DEEP_SKY_BLUE") \
    item_(RGB_COLOR_DODGER_BLUE, "RGB_COLOR_DODGER_BLUE") \
    item_(RGB_COLOR_LIGHT_BLUE, "RGB_COLOR_LIGHT_BLUE") \
    item_(RGB_COLOR_SKY_BLUE, "RGB_COLOR_SKY_BLUE") \
    item_(RGB_COLOR_LIGHT_SKY_BLUE, "RGB_COLOR_LIGHT_SKY_BLUE") \
    item_(RGB_COLOR_MIDNIGHT_BLUE, "RGB_COLOR_MIDNIGHT_BLUE") \
    item_(RGB_COLOR_DARK_BLUE, "RGB_COLOR_DARK_BLUE") \
    item_(RGB_COLOR_MEDIUM_BLUE, "RGB_COLOR_MEDIUM_BLUE") \
    item_(RGB_COLOR_ROYAL_BLUE, "RGB_COLOR_ROYAL_BLUE") \
    item_(RGB_COLOR_BLUE_VIOLET, "RGB_COLOR_BLUE_VIOLET") \
    item_(RGB_COLOR_INDIGO, "RGB_COLOR_INDIGO") \
    item_(RGB_COLOR_DARK_SLATE_BLUE, "RGB_COLOR_DARK_SLATE_BLUE") \
    item_(RGB_COLOR_SLATE_BLUE, "RGB_COLOR_SLATE_BLUE") \
    item_(RGB_COLOR_MEDIUM_SLATE_BLUE, "RGB_COLOR_MEDIUM_SLATE_BLUE") \
    item_(RGB_COLOR_MEDIUM_PURPLE, "RGB_COLOR_MEDIUM_PURPLE") \
    item_(RGB_COLOR_DARK_MAGENTA, "RGB_COLOR_DARK_MAGENTA") \
    item_(RGB_COLOR_DARK_VIOLET, "RGB_COLOR_DARK_VIOLET") \
    item_(RGB_COLOR_DARK_ORCHID, "RGB_COLOR_DARK_ORCHID") \
    item_(RGB_COLOR_MEDIUM_ORCHID, "RGB_COLOR_MEDIUM_ORCHID") \
    item_(RGB_COLOR_THISTLE, "RGB_COLOR_THISTLE") \
    item_(RGB_COLOR_PLUM, "RGB_COLOR_PLUM") \
    item_(RGB_COLOR_VIOLET, "RGB_COLOR_VIOLET") \
    item_(RGB_COLOR_ORCHID, "RGB_COLOR_ORCHID") \
    item_(RGB_COLOR_MEDIUM_VIOLET_RED, "RGB_COLOR_MEDIUM_VIOLET_RED") \
    item_(RGB_COLOR_PALE_VIOLET_RED, "RGB_COLOR_PALE_VIOLET_RED") \
    item_(RGB_COLOR_DEEP_PINK, "RGB_COLOR_DEEP_PINK") \
    item_(RGB_COLOR_HOT_PINK, "RGB_COLOR_HOT_PINK") \
    item_(RGB_COLOR_LIGHT_PINK, "RGB_COLOR_LIGHT_PINK") \
    item_(RGB_COLOR_PINK, "RGB_COLOR_PINK") \
    item_(RGB_COLOR_ANTIQUE_WHITE, "RGB_COLOR_ANTIQUE_WHITE") \
    item_(RGB_COLOR_BEIGE, "RGB_COLOR_BEIGE") \
    item_(RGB_COLOR_BISQUE, "RGB_COLOR_BISQUE") \
    item_(RGB_COLOR_BLANCHED_ALMOND, "RGB_COLOR_BLANCHED_ALMOND") \
    item_(RGB_COLOR_WHEAT, "RGB_COLOR_WHEAT") \
    item_(RGB_COLOR_CORN_SILK, "RGB_COLOR_CORN_SILK") \
    item_(RGB_COLOR_LEMON_CHIFFON, "RGB_COLOR_LEMON_CHIFFON") \
    item_(RGB_COLOR_LIGHT_GOLDEN_ROD_YELLOW, "RGB_COLOR_LIGHT_GOLDEN_ROD_YELLOW") \
    item_(RGB_COLOR_LIGHT_YELLOW, "RGB_COLOR_LIGHT_YELLOW") \
    item_(RGB_COLOR_SADDLE_BROWN, "RGB_COLOR_SADDLE_BROWN") \
    item_(RGB_COLOR_SIENNA, "RGB_COLOR_SIENNA") \
    item_(RGB_COLOR_CHOCOLATE, "RGB_COLOR_CHOCOLATE") \
    item_(RGB_COLOR_PERU, "RGB_COLOR_PERU") \
    item_(RGB_COLOR_SANDY_BROWN, "RGB_COLOR_SANDY_BROWN") \
    item_(RGB_COLOR_BURLY_WOOD, "RGB_COLOR_BURLY_WOOD") \
    item_(RGB_COLOR_TAN, "RGB_COLOR_TAN") \
    item_(RGB_COLOR_ROSY_BROWN, "RGB_COLOR_ROSY_BROWN") \
    item_(RGB_COLOR_MOCCASIN, "RGB_COLOR_MOCCASIN") \
    item_(RGB_COLOR_NAVAJO_WHITE, "RGB_COLOR_NAVAJO_WHITE") \
    item_(RGB_COLOR_PEACH_PUFF, "RGB_COLOR_PEACH_PUFF") \
    item_(RGB_COLOR_MISTY_ROSE, "RGB_COLOR_MISTY_ROSE") \
    item_(RGB_COLOR_LAVENDAR_BLUSH, "RGB_COLOR_LAVENDAR_BLUSH") \
    item_(RGB_COLOR_LINEN, "RGB_COLOR_LINEN") \
    item_(RGB_COLOR_OLD_LACE, "RGB_COLOR_OLD_LACE") \
    item_(RGB_COLOR_PAPAYA_WHIP, "RGB_COLOR_PAPAYA_WHIP") \
    item_(RGB_COLOR_SEA_SHELL, "RGB_COLOR_SEA_SHELL") \
    item_(RGB_COLOR_MINT_CREAM, "RGB_COLOR_MINT_CREAM") \
    item_(RGB_COLOR_SLATE_GRAY, "RGB_COLOR_SLATE_GRAY") \
    item_(RGB_COLOR_LIGHT_SLATE_GRAY, "RGB_COLOR_LIGHT_SLATE_GRAY") \
    item_(RGB_COLOR_LIGHT_STEEL_BLUE, "RGB_COLOR_LIGHT_STEEL_BLUE") \
    item_(RGB_COLOR_LAVENDER, "RGB_COLOR_LAVENDER") \
    item_(RGB_COLOR_FLORAL_WHITE, "RGB_COLOR_FLORAL_WHITE") \
    item_(RGB_COLOR_ALICE_BLUE, "RGB_COLOR_ALICE_BLUE") \
    item_(RGB_COLOR_GHOST_WHITE, "RGB_COLOR_GHOST_WHITE") \
    item_(RGB_COLOR_HONEYDEW, "RGB_COLOR_HONEYDEW") \
    item_(RGB_COLOR_IVORY, "RGB_COLOR_IVORY") \
    item_(RGB_COLOR_AZURE, "RGB_COLOR_AZURE") \
    item_(RGB_COLOR_SNOW, "RGB_COLOR_SNOW") \
    item_(RGB_COLOR_DIM_GRAY, "RGB_COLOR_DIM_GRAY") \
    item_(RGB_COLOR_DIM_GREY, "RGB_COLOR_DIM_GREY") \
    item_(RGB_COLOR_GREY, "RGB_COLOR_GREY") \
    item_(RGB_COLOR_DARK_GRAY, "RGB_COLOR_DARK_GRAY") \
    item_(RGB_COLOR_DARK_GREY, "RGB_COLOR_DARK_GREY") \
    item_(RGB_COLOR_LIGHT_GRAY, "RGB_COLOR_LIGHT_GRAY") \
    item_(RGB_COLOR_LIGHT_GREY, "RGB_COLOR_LIGHT_GREY") \
    item_(RGB_COLOR_GAINSBORO, "RGB_COLOR_GAINSBORO") \
    item_(RGB_COLOR_WHITE_SMOKE, "RGB_COLOR_WHITE_SMOKE") \
    item_(RGB_COLOR_BADEMJANI, "RGB_COLOR_BADEMJANI")

#ifdef __cplusplus
extern "C" {
#endif
HPS_ENUM_DECLARE(RgbColor, rgb_color, RGB_COLOR_ITEMS);
#ifdef __cplusplus
}
#endif
/* ================================================================================================================================= */
#ifdef __cplusplus
extern "C" {
#endif

unsigned int rgb_color_get_rgb(unsigned char red_value, unsigned char green_value, unsigned char blue_value);
unsigned int rgb_color_get_orgb(unsigned char opacity_value, unsigned char red_value, unsigned char green_value, unsigned char blue_value);
/* ================================================================================================================================= */
unsigned int rgb_color_get_color(unsigned char opacity_value, unsigned int input_rgb_color);
/* ================================================================================================================================= */
int rgb_color_set_opacity(unsigned int* thisRgbColor, unsigned char opacity_value);
int rgb_color_set_red(unsigned int* thisRgbColor, unsigned char red_value);
int rgb_color_set_green(unsigned int* thisRgbColor, unsigned char green_value);
int rgb_color_set_blue(unsigned int* thisRgbColor, unsigned char blue_value);
/* ================================================================================================================================= */
int rgb_color_get_opacity(unsigned int* thisRgbColor, unsigned char* outputOpacity);
int rgb_color_get_red(unsigned int* thisRgbColor, unsigned char* outputRed);
int rgb_color_get_green(unsigned int* thisRgbColor, unsigned char* outputGreen);
int rgb_color_get_blue(unsigned int* thisRgbColor, unsigned char* outputBlue);
/* ================================================================================================================================= */

/* ================================================================================================================================= */

#ifdef __cplusplus
}
#endif

#endif /* !_RGB_COLOR_H */





