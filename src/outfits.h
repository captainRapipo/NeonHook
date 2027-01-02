// Outfits for Jason and Lucia, picked from fits people share on gtafits.com; each one names its maker.
// The pieces are the game's own clothes, by the 32-bit key of their item. The keys are from Kerosene's catalogue
// (src/wardrobe_catalog.inc, MIT: see third_party/kerosene/LICENSE). Hair, makeup, tattoos and piercings are left out.
#pragma once
#include <cstdint>

namespace outfits {

enum class Place : uint8_t { Top, Legs, Outer, Feet, Socks, Hat, Glasses, Neck, Wrist, Ring, Dress, Count };
struct Piece {
    Place place;
    uint32_t item;
};
struct Outfit {
    const char *name, *by;
    const Piece* pieces;
    int count;
};

inline constexpr Piece kJason0[] = {  // Leonida Nights
    {Place::Top, 0x6BE78B02},  // Basic Ringer Tank (White)
    {Place::Legs, 0xC6D127E8},  // Loose Linen Pants (Cream & Brown Pinstripe)
    {Place::Glasses, 0x0DBC2704},  // Double Bar Aviators (Gold & Burgundy)
    {Place::Wrist, 0x3CA00518},  // Crowex Octane 'Bobby Ambrose' (Gold & Green)
};
inline constexpr Piece kJason1[] = {  // arcticbutch's fit
    {Place::Top, 0x457F5016},  // Drip Drops T-Shirt (Black)
    {Place::Top, 0x14F5B874},  // Short Sleeve Shirt (Black Jacquard)
    {Place::Neck, 0xD22EB460},  // Fine Curb Chain (Silver)
    {Place::Wrist, 0x8459F6C8},  // Takio Digital Sports Watch (Silver & Black)
};
inline constexpr Piece kJason2[] = {  // Urban Elegance
    {Place::Top, 0xC73699C1},  // Boxy Crew Neck T-Shirt (White)
    {Place::Legs, 0xFE7D8845},  // Eris Origins Shorts (Light Gray Melange & White)
    {Place::Feet, 0x7EDAF3A2},  // Eris Rook 1 High Origins (White)
    {Place::Hat, 0x40CFF4FB},  // Eris Origins Cap (Light Gray Melange & White)
    {Place::Glasses, 0x7386601B},  // Classic Aviators (Silver & Smoky)
};
inline constexpr Piece kJason3[] = {  // betta_rdr2's fit
    {Place::Top, 0x02C11CE8},  // Rib Knit Polo Shirt (Black)
    {Place::Legs, 0x8E52BB0F},  // Slim Pressed Crease Pants (Dark Slate)
    {Place::Glasses, 0x3E2AB6EF},  // Square Shades (Black)
};
inline constexpr Piece kJason4[] = {  // Downtown Overcast
    {Place::Top, 0x8ED95DE0},  // Adorn Zip Neck Sweater (Navy & Cream)
    {Place::Legs, 0xEB346EDF},  // Basketball Shorts (Midnight Blue)
    {Place::Feet, 0x6B41CC32},  // Eris Strife 90 (Gray, Black & Blue)
    {Place::Hat, 0xB719768A},  // Slouch Beanie (Gray Heather Melange)
};
inline constexpr Piece kJason5[] = {  // Game Day Duo
    {Place::Top, 0x56D63153},  // Velasco 2 Jersey (White & Navy)
    {Place::Legs, 0x8243F047},  // Slim Fit Chino Shorts (Navy Linen)
    {Place::Feet, 0xB2AD6316},  // Eris Rise Low (Navy, White & Gray)
    {Place::Glasses, 0xCEE6F64D},  // Rimless Metal Shades (Gold & Clear)
    {Place::Wrist, 0xD683C528},  // Crowex Ambassador (Platinum & Diamond)
    {Place::Wrist, 0x2E3412DD},  // Heavy Cuban Link Bracelet (Silver)
    {Place::Ring, 0x38B3064E},  // Signet Ring (Silver)
};
inline constexpr Piece kJason6[] = {  // White & Black
    {Place::Top, 0x7FE44D8C},  // Cuban Shirt (White Silk)
    {Place::Legs, 0x8E52BB0F},  // Slim Pressed Crease Pants (Dark Slate)
    {Place::Feet, 0x376B69E8},  // Eris Rise Low Origins (White)
    {Place::Neck, 0xD22EB460},  // Fine Curb Chain (Silver)
    {Place::Wrist, 0x4FE62BA4},  // Crowex Octane 'Orca' (Steel & Black)
};
inline constexpr Piece kJason7[] = {  // Matching Red
    {Place::Top, 0xC73699C1},  // Boxy Crew Neck T-Shirt (White)
    {Place::Top, 0x960AE562},  // MID Energy Short Sleeve Shirt (Red & Gray Grid Checked)
    {Place::Legs, 0xAA5321E5},  // Old Denim Cutoffs (Medium Faded Black)
    {Place::Feet, 0xD3B2C802},  // Eris Rise Low (White & Red)
    {Place::Neck, 0x9F53559E},  // Sovereign Pendant (Silver)
    {Place::Wrist, 0xC30ADF25},  // Cuban Link Bracelet (Silver)
    {Place::Ring, 0x252E869B},  // Lion Signet Ring (Gold)
};
inline constexpr Piece kJason8[] = {  // Street League
    {Place::Top, 0xEDFE3970},  // F.C. MID Polo Shirt (Black)
    {Place::Legs, 0xEDD918F6},  // Santo Capra Track Shorts (Black)
    {Place::Feet, 0xA1778775},  // Eris Strife 360 Basics (White & Black)
    {Place::Glasses, 0x81B55BE3},  // Rimless Metal Shades (Red Tortoiseshell & Olive)
};
inline constexpr Piece kJason9[] = {  // dstqrkey's fit
    {Place::Outer, 0x058C8F69},  // Weathered Twin Pocket Bomber (Dark Brown)
    {Place::Ring, 0x38B3064E},  // Signet Ring (Silver)
};
inline constexpr Piece kJason10[] = {  // Tennis Date
    {Place::Top, 0xAFEC22C6},  // Crew Neck T-Shirt (White)
    {Place::Top, 0xB2722511},  // THIS/THAT Zip Neck Sweater (White Heather Melange)
    {Place::Legs, 0x1DECACF2},  // Slim Fit Chino Shorts (Ivory Linen)
    {Place::Feet, 0x4A5B3B32},  // Classic Low Tops (White & Black)
    {Place::Socks, 0x1CD3F55F},  // Plain Sports Socks (White)
    {Place::Glasses, 0xB3721C17},  // Round Half-Rim Shades (Tortoiseshell & Navy)
};
inline constexpr Piece kJason11[] = {  // notrllysage's fit
    {Place::Top, 0x410C2B42},  // Crew Neck T-Shirt (New Navy)
    {Place::Legs, 0x4FDB59CF},  // Basketball Shorts (Black)
    {Place::Socks, 0x1CD3F55F},  // Plain Sports Socks (White)
    {Place::Hat, 0xB719768A},  // Slouch Beanie (Gray Heather Melange)
};
inline constexpr Outfit kJason[] = {
    {"Leonida Nights", "By @Enel on gtafits.com", kJason0, 4},
    {"arcticbutch's fit", "By @arcticbutch on gtafits.com", kJason1, 4},
    {"Urban Elegance", "By @elynfa on gtafits.com", kJason2, 5},
    {"betta_rdr2's fit", "By @betta_rdr2 on gtafits.com", kJason3, 3},
    {"Downtown Overcast", "By @elynfa on gtafits.com", kJason4, 4},
    {"Game Day Duo", "By @witchydollz on gtafits.com", kJason5, 7},
    {"White & Black", "By @5izt on gtafits.com", kJason6, 5},
    {"Matching Red", "By @Koltonyo on gtafits.com", kJason7, 7},
    {"Street League", "By @Streetfeel on gtafits.com", kJason8, 4},
    {"dstqrkey's fit", "By @dstqrkey on gtafits.com", kJason9, 2},
    {"Tennis Date", "By @angelies on gtafits.com", kJason10, 6},
    {"notrllysage's fit", "By @notrllysage on gtafits.com", kJason11, 4},
};

inline constexpr Piece kLucia0[] = {  // ViceCityBaddie's fit
    {Place::Top, 0xCBC49EB2},  // Tie Front Shrug (Ivory Crochet)
    {Place::Legs, 0xEE2CA284},  // Open Denim Cutoffs (Medium Faded Indigo)
    {Place::Wrist, 0x2D366A6F},  // Double Chain Identity Bracelet (Gold)
};
inline constexpr Piece kLucia1[] = {  // Casual
    {Place::Top, 0x49B92D9F},  // Bigness Bra Top (White)
    {Place::Top, 0xAAB7BDA4},  // Heat Zipped Hoodie (Muted Brown)
    {Place::Legs, 0xE75209B5},  // Lightweight Cargos (Camel)
    {Place::Feet, 0x6DEB7B70},  // Eris Rook 1 High Origins (White)
    {Place::Hat, 0x1C7908E8},  // MID Vintage Cap (Ivory)
    {Place::Glasses, 0xC2F2DD65},  // Rimless Metal Shades (Platinum & Teal)
    {Place::Neck, 0xC3A087DC},  // Boxing Glove Pendant (Gold)
};
inline constexpr Piece kLucia2[] = {  // 90s Hip Hop
    {Place::Top, 0x154503DC},  // Square Scoop Sports Bra (Ivory)
    {Place::Top, 0x45D40B48},  // Velasco 2 Jersey (White & Navy)
    {Place::Legs, 0x51D612F9},  // Pleated Mini Skirt (White)
    {Place::Hat, 0xBA12CBEE},  // Rear Tied Headscarf (Magenta Satin)
    {Place::Neck, 0xC3A087DC},  // Boxing Glove Pendant (Gold)
    {Place::Wrist, 0x6E374980},  // Triple Bangle Set (Gold)
    {Place::Ring, 0x068C4C99},  // Assorted Thrift Rings (Gold)
};
inline constexpr Piece kLucia3[] = {  // Urban Elegance
    {Place::Top, 0x49B92D9F},  // Bigness Bra Top (White)
    {Place::Top, 0xFDDA0E89},  // Onguard Fleece Sweatshirt (Light Gray Heather Melange)
    {Place::Legs, 0x4E9CE8BE},  // Eris Origins Track Pants (Gray Space Dye & White Stripe)
    {Place::Feet, 0x4816A7BF},  // Eris Rook 1 High (White & Fluoro Yellow)
    {Place::Hat, 0x9E4FDDE4},  // Eris Origins Cap (Gray Space Dye & White)
};
inline constexpr Piece kLucia4[] = {  // Downtown Overcast
    {Place::Top, 0xF0E27C75},  // Thin Stretch Bandeau (White)
    {Place::Legs, 0x81B80FB2},  // Cuffed Joggers (Midnight Blue)
    {Place::Outer, 0xA0CD7BE2},  // Long Sleeve Shrug (Midnight Blue Lace)
    {Place::Feet, 0xCFB176B0},  // Eris Strife 90 (Gray, Black & Blue)
    {Place::Hat, 0x6E425B34},  // Rib Knit Beanie (Gray Heather Melange)
};
inline constexpr Piece kLucia5[] = {  // Leopard Chic
    {Place::Top, 0x48314B75},  // Long Sleeve Satin Blouse (Champagne)
    {Place::Legs, 0xDA92F3D7},  // Short Cutoffs (Light Faded Indigo)
    {Place::Feet, 0x8E8728CE},  // Knee High Leather Boots (Cream Leopard Snakeskin)
    {Place::Hat, 0x9305FDD5},  // Silk Headscarf (Leopard Print)
};
inline constexpr Piece kLucia6[] = {  // Game Day Duo
    {Place::Top, 0x154503DC},  // Square Scoop Sports Bra (Ivory)
    {Place::Top, 0x45D40B48},  // Velasco 2 Jersey (White & Navy)
    {Place::Legs, 0xB4CED8ED},  // Pleated Mini Skirt (Midnight Blue Pinstripe)
    {Place::Feet, 0x1AC4682C},  // Cushioned High Tops (White Mono)
    {Place::Neck, 0x0767B679},  // Paperclip Chain Necklace (Gold)
    {Place::Wrist, 0xC30268DA},  // Heavy Cuban Link Bracelet (Silver)
};
inline constexpr Piece kLucia7[] = {  // White & Black
    {Place::Top, 0xDB670846},  // Sleeveless Turtleneck Bodysuit (White)
    {Place::Legs, 0xDF709AA2},  // High Split Maxi Skirt (Black Satin)
    {Place::Feet, 0x0A2002BF},  // Eris Rise Low Origins (White)
};
inline constexpr Piece kLucia8[] = {  // Orange Racing
    {Place::Top, 0x617AD17B},  // I Love Latinas Crop Top (White)
    {Place::Legs, 0xA707BD6E},  // Used Baggy Jeans (Black Leather)
    {Place::Outer, 0x672BA069},  // Imorol Racer Jacket (Black, Orange & Yellow)
    {Place::Feet, 0xA32434BD},  // Eris Rise Low Customs (Sandstone & Dark Red)
    {Place::Neck, 0x058D22F6},  // Double Chain Necklace (Gold)
    {Place::Ring, 0x068C4C99},  // Assorted Thrift Rings (Gold)
};
inline constexpr Piece kLucia9[] = {  // Urban Baddie
    {Place::Top, 0x2DB3D228},  // Ribbon Tie Bikini Top (Black & Taupe)
    {Place::Legs, 0x5D8591E7},  // Cuffed Utility Cargos (Black)
    {Place::Outer, 0x7BFEB245},  // Long Sleeve Shrug (Black)
    {Place::Feet, 0x870F7914},  // Weathered Eris Rise Low (Red-Green Stripes & Marbled)
};
inline constexpr Piece kLucia10[] = {  // Matching Red
    {Place::Top, 0xE6205369},  // Tie Front Shrug (Russet Crochet)
    {Place::Legs, 0xEE2CA284},  // Open Denim Cutoffs (Medium Faded Indigo)
    {Place::Outer, 0xA20A9626},  // Cloax Racer Jacket (Red & White)
    {Place::Feet, 0xC9441E43},  // Knee High Leather Boots (Burgundy)
    {Place::Glasses, 0x88390D3D},  // Edgy Cat Eye Shades (Rhinestone & Black)
    {Place::Ring, 0xF800AF82},  // Assorted Thrift Rings (Silver)
};
inline constexpr Piece kLucia11[] = {  // Tennis Date
    {Place::Top, 0x1546D86B},  // Halterneck Crop Top (White)
    {Place::Legs, 0x51D612F9},  // Pleated Mini Skirt (White)
    {Place::Feet, 0x63EBB062},  // Classic Low Tops (White & Navy)
    {Place::Socks, 0x12510F45},  // Plain Sports Socks (White)
    {Place::Glasses, 0x2B1BD311},  // Round Rimless Shades (Silver & Black)
    {Place::Neck, 0xC3A087DC},  // Boxing Glove Pendant (Gold)
    {Place::Ring, 0x068C4C99},  // Assorted Thrift Rings (Gold)
};
inline constexpr Piece kLucia12[] = {  // notrllysage's fit
    {Place::Top, 0x97E3270F},  // One Shoulder Crop Top (White)
    {Place::Legs, 0x777C2C02},  // Second-Hand Bootcut Jeans (Medium Sand Wash)
    {Place::Socks, 0x12510F45},  // Plain Sports Socks (White)
    {Place::Hat, 0x258122D1},  // Rear Tied Headscarf (Orange Paisley)
};
inline constexpr Piece kLucia13[] = {  // Sports Fan
    {Place::Top, 0xF0E27C75},  // Thin Stretch Bandeau (White)
    {Place::Top, 0x45D40B48},  // Velasco 2 Jersey (White & Navy)
    {Place::Legs, 0xD565A90C},  // Pre-Loved Baggy Cargos (Stone)
    {Place::Neck, 0x058D22F6},  // Double Chain Necklace (Gold)
};
inline constexpr Outfit kLucia[] = {
    {"ViceCityBaddie's fit", "By @ViceCityBaddie on gtafits.com", kLucia0, 3},
    {"Casual", "By @DunksFentDealer on gtafits.com", kLucia1, 7},
    {"90s Hip Hop", "By @scyto_ on gtafits.com", kLucia2, 7},
    {"Urban Elegance", "By @elynfa on gtafits.com", kLucia3, 5},
    {"Downtown Overcast", "By @elynfa on gtafits.com", kLucia4, 5},
    {"Leopard Chic", "By @nate5977 on gtafits.com", kLucia5, 4},
    {"Game Day Duo", "By @witchydollz on gtafits.com", kLucia6, 6},
    {"White & Black", "By @5izt on gtafits.com", kLucia7, 3},
    {"Orange Racing", "By @pleasekeys on gtafits.com", kLucia8, 6},
    {"Urban Baddie", "By @smerfeta on gtafits.com", kLucia9, 4},
    {"Matching Red", "By @Koltonyo on gtafits.com", kLucia10, 6},
    {"Tennis Date", "By @angelies on gtafits.com", kLucia11, 7},
    {"notrllysage's fit", "By @notrllysage on gtafits.com", kLucia12, 4},
    {"Sports Fan", "By @Lyre on gtafits.com", kLucia13, 4},
};

}  // namespace outfits
