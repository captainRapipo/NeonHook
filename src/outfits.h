// Outfits for Jason and Lucia, picked from fits people share on gtafits.com; each one names its maker.
// The pieces are the game's own clothes, by the 32-bit key of their item. The keys are from Kerosene's catalogue
// (src/wardrobe_catalog.inc, MIT: see third_party/kerosene/LICENSE). Hair, makeup, tattoos and piercings are left out.
// Hair to Count are the parts src/hair.h lists.
#pragma once
#include <cstdint>

namespace outfits {

enum class Place : uint8_t { Top, Legs, Outer, Feet, Socks, Hat, Glasses, Neck, Wrist, Ring, Dress, Mask, Armor, Hair, HairColor, Beard, BeardColor, Count };
struct Piece {
    Place place;
    uint32_t item;
};
// What an outfit looks like; some are more than one. Sorted by hand.
enum Style : uint16_t { Casual = 1, Sporty = 2, Street = 4, Luxury = 8, NightOut = 16, Western = 32, Tactical = 64, Rock = 128, Summer = 256 };
struct Outfit {
    const char *name, *by;
    const Piece* pieces;
    int count;
    uint16_t styles;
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
inline constexpr Piece kJason12[] = {  // giobiwanx's fit
    {Place::Top, 0x0D778A04},  // Slim Fit Long Sleeve Shirt (Baby Blue Pinstripe)
    {Place::Legs, 0x734B85F8},  // Worn Leather Jeans (Dark Brown)
    {Place::Outer, 0x446DA60C},  // Canvas Chore Jacket (Tan)
    {Place::Feet, 0x732D78EA},  // Chelsea Boots (Brown Leather)
    {Place::Hat, 0xB7D93472},  // Genuine Cowboy Hat (Brown Leather)
};
inline constexpr Piece kJason13[] = {  // Fight Club
    {Place::Top, 0xC2C0155D},  // Hawaiian Shirt (White Desert Island)
    {Place::Legs, 0x22E2568E},  // Distressed Slim Fit Jeans (Raw Indigo)
    {Place::Outer, 0x058C8F69},  // Weathered Twin Pocket Bomber (Dark Brown)
    {Place::Feet, 0x66A18CAD},  // Old Leather Work Boots (Distressed Faded Black)
    {Place::Glasses, 0x459978A5},  // Square Navigators (Gold & Orange)
    {Place::Neck, 0xF454BFE1},  // Classic Curb Chain (Dull Silver)
};
inline constexpr Piece kJason14[] = {  // FroggyDoodle's fit
    {Place::Top, 0xBC75E802},  // Slim Fit Long Sleeve Shirt (Black)
    {Place::Legs, 0x51A9C1BE},  // Straight Pressed Crease Pants (Black)
    {Place::Outer, 0x9519B992},  // Fitted Suit Jacket (Black)
    {Place::Feet, 0x46CEFAEC},  // Wingtip Brogues (Black Leather)
};
inline constexpr Piece kJason15[] = {  // Billy Butcher
    {Place::Top, 0x854A5AC4},  // Hawaiian Shirt (Black & Gray Floral)
    {Place::Legs, 0x08E4B12C},  // Worn Leather Jeans (Black)
    {Place::Outer, 0xA1102DB4},  // Eris Elite Windbreaker (Black Ripstop)
    {Place::Feet, 0x659CEB3E},  // Logger Boots (Black Leather)
};
inline constexpr Piece kJason16[] = {  // Sicario
    {Place::Top, 0x1DA98913},  // Slim Crew Neck T-Shirt (Black)
    {Place::Legs, 0x436606B6},  // Kneepad Utility Cargos (Black Camo)
    {Place::Hat, 0x2900AE77},  // Army Cap (Black)
    {Place::Glasses, 0x4DE8A2C7},  // Curved Wrap Shades (Black)
    {Place::Mask, 0xE8FFF6CB},  // Bandana (Charcoal Gun Paisley)
    {Place::Armor, 0x63EEBFA8},  // Body Armor (Black)
};
inline constexpr Piece kJason17[] = {  // Tactical Covert Ops
    {Place::Top, 0x2EB4CF52},  // Quarter Zip Tactical Shirt (Gray Camo)
    {Place::Legs, 0x7DCFB6C3},  // Slim Classic Cargos (Black Contrast Stitch)
    {Place::Feet, 0xC906E1C8},  // Lightweight Tactical Boots (Black)
    {Place::Glasses, 0xDCA6CA06},  // Thick Wrap Shades (Black & Blue)
    {Place::Mask, 0x75549C46},  // Neck Gaiter (Black)
    {Place::Armor, 0x63EEBFA8},  // Body Armor (Black)
};
inline constexpr Piece kJason18[] = {  // Western Vibes
    {Place::Top, 0xFFBEEE93},  // Slim Fit Long Sleeve Shirt (Midnight Blue)
    {Place::Legs, 0x734B85F8},  // Worn Leather Jeans (Dark Brown)
    {Place::Outer, 0x446DA60C},  // Canvas Chore Jacket (Tan)
    {Place::Hat, 0xB7D93472},  // Genuine Cowboy Hat (Brown Leather)
};
inline constexpr Piece kJason19[] = {  // Off duty
    {Place::Top, 0xAFEC22C6},  // Crew Neck T-Shirt (White)
    {Place::Legs, 0xD78A2472},  // Bigness Popper Joggers (Rich Olive & White)
    {Place::Glasses, 0x349C8D36},  // Shooting Glasses (Black & Yellow)
    {Place::Neck, 0x7394658E},  // Classic Cuban Chain (Gold)
    {Place::Wrist, 0xC4B12183},  // Crowex Ambassador 'Sprunk' (White Gold & Green)
    {Place::Ring, 0x476DA3C3},  // Signet Ring (Gold)
};
inline constexpr Piece kJason20[] = {  // Fight Club Vibes
    {Place::Top, 0xF4AFF404},  // Long Sleeve Cuban Shirt (White)
    {Place::Legs, 0xA322D711},  // Stained Slim Fit Jeans (Raw Indigo)
    {Place::Outer, 0x058C8F69},  // Weathered Twin Pocket Bomber (Dark Brown)
    {Place::Feet, 0x04AADDDD},  // Logger Boots (Dark Brown Leather)
    {Place::Glasses, 0x459978A5},  // Square Navigators (Gold & Orange)
    {Place::Neck, 0x572082D2},  // Classic Curb Chain (Silver)
};
inline constexpr Piece kJason21[] = {  // Mr & Mrs
    {Place::Top, 0x1DEDADEC},  // Slim Fit Long Sleeve Shirt (White)
    {Place::Legs, 0xB8C5B8B6},  // Relaxed Pressed Crease Pants (Black Pinstripe)
    {Place::Feet, 0x83D4F3FB},  // Wingtip Brogues (Chestnut Patent Leather)
    {Place::Glasses, 0x43247B02},  // Thick Square Shades (Tortoiseshell & Blue)
    {Place::Wrist, 0x4FE62BA4},  // Crowex Octane 'Orca' (Steel & Black)
    {Place::Ring, 0x386CAD17},  // Lion Signet Ring (Silver)
};
inline constexpr Piece kJason22[] = {  // Walter White
    {Place::Top, 0xE5D9CFBC},  // Long Sleeve Cuban Shirt (Icy Blue)
    {Place::Legs, 0xC6D127E8},  // Loose Linen Pants (Cream & Brown Pinstripe)
    {Place::Outer, 0x14D3075A},  // Double Pocket Zip Jacket (Olive)
    {Place::Feet, 0x9C923016},  // Horsebit Loafers (Brown Leather & Gold)
};
inline constexpr Piece kJason23[] = {  // Supernatural
    {Place::Top, 0x79534065},  // Basic Jersey T-Shirt (Faded Black)
    {Place::Legs, 0xF47BA101},  // Vintage Straight Jeans (Medium Faded Indigo)
    {Place::Outer, 0x058C8F69},  // Weathered Twin Pocket Bomber (Dark Brown)
    {Place::Feet, 0xD7B65029},  // Ankle Cushion Logger Boots (Black Leather)
};
inline constexpr Piece kJason24[] = {  // Johnny Silverhand
    {Place::Top, 0x88F2A244},  // Regular Ringer Tank (Faded Black)
    {Place::Legs, 0x734B85F8},  // Worn Leather Jeans (Dark Brown)
    {Place::Feet, 0x2FF8FFF7},  // Logger Boots (Faded Black Leather)
    {Place::Glasses, 0xF9F575BD},  // Double Bar Aviators (Silver & Mirrored)
    {Place::Armor, 0x63EEBFA8},  // Body Armor (Black)
    {Place::Neck, 0xF454BFE1},  // Classic Curb Chain (Dull Silver)
    {Place::Wrist, 0xE0BA88E2},  // Heavy Skull Link Bracelet (Black Obsidian)
    {Place::Ring, 0x386CAD17},  // Lion Signet Ring (Silver)
};
inline constexpr Piece kJason25[] = {  // Wild West to Vice City
    {Place::Top, 0x27B29C32},  // Cuban Shirt (Black Silk)
    {Place::Legs, 0xA8CB0881},  // Pre-Owned Straight Jeans (Faded Chocolate)
    {Place::Outer, 0x058C8F69},  // Weathered Twin Pocket Bomber (Dark Brown)
    {Place::Feet, 0x7D943A92},  // Leather Work Boots (Dark Brown)
    {Place::Hat, 0xB7D93472},  // Genuine Cowboy Hat (Brown Leather)
    {Place::Mask, 0xE8FFF6CB},  // Bandana (Charcoal Gun Paisley)
    {Place::Neck, 0xE48FD922},  // Fine Curb Chain (Gold)
    {Place::Wrist, 0xBA89023B},  // Braided Leather Bracelet (Chestnut)
    {Place::Wrist, 0x36F94694},  // Multi Bracelet Set (Brown Leather & Silver)
    {Place::Ring, 0x252E869B},  // Lion Signet Ring (Gold)
};
inline constexpr Piece kJason26[] = {  // Jax Teller
    {Place::Top, 0x8D98AFDF},  // Old Flannel Shirt (Black & Beige Plaid)
    {Place::Outer, 0x20603C91},  // Hinterland Gilet (Black)
    {Place::Feet, 0x376B69E8},  // Eris Rise Low Origins (White)
    {Place::Glasses, 0x4DE8A2C7},  // Curved Wrap Shades (Black)
};
inline constexpr Piece kJason27[] = {  // Logan
    {Place::Legs, 0xBED5C9D4},  // Slinger Regular Fit Jeans (Raw Indigo)
    {Place::Outer, 0xF5E1AE96},  // Bigness Bomber Jacket (Muted Brown Leather)
    {Place::Feet, 0xE914F2E6},  // Ankle Cushion Logger Boots (Chestnut Leather)
};
inline constexpr Piece kJason28[] = {  // The Aristocrat
    {Place::Top, 0xBC75E802},  // Slim Fit Long Sleeve Shirt (Black)
    {Place::Legs, 0x2BDB9191},  // Loose Linen Pants (Black)
    {Place::Outer, 0x2E9D4408},  // Single Breasted Blazer (Black)
    {Place::Feet, 0xC6928412},  // Penny Loafers (Black Leather)
    {Place::Socks, 0x00663C84},  // Plain Sports Socks (Black)
    {Place::Glasses, 0xCEE6F64D},  // Rimless Metal Shades (Gold & Clear)
    {Place::Mask, 0x75549C46},  // Neck Gaiter (Black)
    {Place::Wrist, 0xE7847A6B},  // Triple Chronograph Watch (Gold Chainlink)
};
inline constexpr Piece kJason29[] = {  // Leon S. Kennedy
    {Place::Top, 0xFFBEEE93},  // Slim Fit Long Sleeve Shirt (Midnight Blue)
    {Place::Legs, 0x2BDB9191},  // Loose Linen Pants (Black)
    {Place::Feet, 0x8CD5D915},  // Leather Work Boots (Black)
    {Place::Armor, 0x63EEBFA8},  // Body Armor (Black)
};
inline constexpr Piece kJason30[] = {  // Brian O'Connor
    {Place::Top, 0xC2E3561C},  // Basic Jersey T-Shirt (White Heather Melange)
    {Place::Legs, 0x55202A2A},  // Pocket Utility Cargos (Beige)
    {Place::Feet, 0x06EB3F37},  // Canvas High Tops (Faded Black)
    {Place::Wrist, 0x8459F6C8},  // Takio Digital Sports Watch (Silver & Black)
};
inline constexpr Piece kJason31[] = {  // The Bay Harbor Butcher
    {Place::Top, 0xD7CAA1CD},  // Henley Top (Olive)
    {Place::Legs, 0xAAE07AF0},  // Tactical Cargos (Earthy Green)
    {Place::Feet, 0xE914F2E6},  // Ankle Cushion Logger Boots (Chestnut Leather)
    {Place::Wrist, 0x3ECF2F6C},  // Triple Chronograph Watch (Platinum Chainlink)
};
inline constexpr Piece kJason32[] = {  // Tony Montana
    {Place::Top, 0xCBAD5EE9},  // Hawaiian Shirt (Red Tiger Print)
    {Place::Legs, 0x3266B406},  // Relaxed Pressed Crease Pants (Cream)
    {Place::Feet, 0x46CEFAEC},  // Wingtip Brogues (Black Leather)
    {Place::Neck, 0x3874B7F7},  // Classic Curb Chain (Gold)
};
inline constexpr Piece kJason33[] = {  // Simple Lovely
    {Place::Top, 0x4DFC5546},  // MID Energy Short Sleeve Shirt (Blue & White Grid Checked)
    {Place::Top, 0x1A403DA7},  // MID High Roller T-Shirt (White)
    {Place::Legs, 0x25C540E7},  // Vintage Popper Joggers (Midnight Blue & White Stripes)
    {Place::Feet, 0x7EDAF3A2},  // Eris Rook 1 High Origins (White)
    {Place::Neck, 0x8214C3F7},  // Sovereign Pendant (Gold)
    {Place::Wrist, 0x6F88A32D},  // Novak Laurent Argonaut (Platinum & Sapphire)
    {Place::Ring, 0x252E869B},  // Lion Signet Ring (Gold)
};
inline constexpr Piece kJason34[] = {  // Vice City Nights
    {Place::Top, 0x02C11CE8},  // Rib Knit Polo Shirt (Black)
    {Place::Legs, 0xA6FB1D31},  // Relaxed Pressed Crease Pants (Oyster Satin)
    {Place::Glasses, 0x3AB3994D},  // Round Shades (Gold & Black)
};
inline constexpr Piece kJason35[] = {  // mydadhatesmemes's fit
    {Place::Top, 0x608A5F98},  // U.S.A.M. Combat School T-Shirt (Stained White)
    {Place::Legs, 0xBC71AD83},  // Straight Jeans (Medium Sand Wash)
    {Place::Outer, 0x1866CB7C},  // Long Sleeve Trucker Jacket (Faded Indigo & Gray Collar)
    {Place::Feet, 0x11FA44B4},  // Ankle Cushion Logger Boots (Dark Brown Leather)
    {Place::Glasses, 0x0DBC2704},  // Double Bar Aviators (Gold & Burgundy)
    {Place::Neck, 0x572082D2},  // Classic Curb Chain (Silver)
};
inline constexpr Piece kJason36[] = {  // iLoveCfer's fit 1
    {Place::Legs, 0x51A9C1BE},  // Straight Pressed Crease Pants (Black)
    {Place::Outer, 0x9519B992},  // Fitted Suit Jacket (Black)
    {Place::Feet, 0x46CEFAEC},  // Wingtip Brogues (Black Leather)
    {Place::Glasses, 0x3E2AB6EF},  // Square Shades (Black)
};
inline constexpr Piece kJason37[] = {  // Artistic_Spring9279's fit 1
    {Place::Top, 0x2EB4CF52},  // Quarter Zip Tactical Shirt (Gray Camo)
    {Place::Legs, 0x436606B6},  // Kneepad Utility Cargos (Black Camo)
    {Place::Mask, 0x75549C46},  // Neck Gaiter (Black)
    {Place::Armor, 0x63EEBFA8},  // Body Armor (Black)
};
inline constexpr Piece kJason38[] = {  // Intellectual
    {Place::Top, 0x79534065},  // Basic Jersey T-Shirt (Faded Black)
    {Place::Legs, 0x2BDB9191},  // Loose Linen Pants (Black)
    {Place::Feet, 0xD7B65029},  // Ankle Cushion Logger Boots (Black Leather)
    {Place::Armor, 0x63EEBFA8},  // Body Armor (Black)
};
inline constexpr Piece kJason39[] = {  // PsychedelicPresident's fit 11
    {Place::Top, 0x3001EE8C},  // Rib Knit Buttoned Shirt (Ivory)
    {Place::Legs, 0x5EB98CAF},  // Relaxed Pressed Crease Pants (Dark Taupe)
    {Place::Outer, 0xC9BF0B89},  // Worn Harrington Jacket (Deep Red)
    {Place::Feet, 0x08D7FE03},  // Wingtip Brogues (Chestnut Leather)
    {Place::Glasses, 0x614A7A58},  // Browline Shades (Black)
};
inline constexpr Piece kJason40[] = {  // Tommy Vercetti
    {Place::Top, 0x54DDB8BE},  // Hawaiian Shirt (Teal Palms)
    {Place::Neck, 0xF454BFE1},  // Classic Curb Chain (Dull Silver)
    {Place::Wrist, 0x3CA00518},  // Crowex Octane 'Bobby Ambrose' (Gold & Green)
};
inline constexpr Piece kJason41[] = {  // Tyler Durden
    {Place::Top, 0x043F3284},  // Hawaiian Shirt (Blue Tropical Huts)
    {Place::Legs, 0x7DE11499},  // Side Stripe Track Pants (Black & White)
    {Place::Outer, 0xC9BF0B89},  // Worn Harrington Jacket (Deep Red)
    {Place::Feet, 0x66A18CAD},  // Old Leather Work Boots (Distressed Faded Black)
    {Place::Glasses, 0x0DBC2704},  // Double Bar Aviators (Gold & Burgundy)
};
inline constexpr Piece kJason42[] = {  // Winter Soldier
    {Place::Top, 0x2EB4CF52},  // Quarter Zip Tactical Shirt (Gray Camo)
    {Place::Legs, 0x436606B6},  // Kneepad Utility Cargos (Black Camo)
    {Place::Feet, 0xC906E1C8},  // Lightweight Tactical Boots (Black)
    {Place::Mask, 0x75549C46},  // Neck Gaiter (Black)
    {Place::Armor, 0x63EEBFA8},  // Body Armor (Black)
};
inline constexpr Piece kJason43[] = {  // Scarface
    {Place::Top, 0x8130866B},  // Long Sleeve Cuban Shirt (Burgundy)
    {Place::Legs, 0x9F06F7E6},  // Loose Linen Pants (Taupe Pinstripe)
    {Place::Outer, 0x531556EB},  // Peaked Lapel Blazer (Taupe Pinstripe)
    {Place::Feet, 0x46CEFAEC},  // Wingtip Brogues (Black Leather)
    {Place::Neck, 0x3874B7F7},  // Classic Curb Chain (Gold)
};
inline constexpr Piece kJason44[] = {  // Summer Beach
    {Place::Legs, 0x6EC63D37},  // Mid Thigh Swim Shorts (White US Flag)
    {Place::Feet, 0xDB1930CD},  // Weathered Eris Rook 1 High (Gold Stars & Stripes)
    {Place::Glasses, 0x5D0F9298},  // Rimless Metal Shades (Rose Gold & Amber)
};
inline constexpr Piece kJason45[] = {  // Kazuma Kiryu
    {Place::Top, 0x3B48E5A6},  // Slim Fit Long Sleeve Shirt (Burgundy Satin)
    {Place::Legs, 0x7E50CBDD},  // Relaxed Pressed Crease Pants (Taupe)
    {Place::Outer, 0xDD87277F},  // Single Breasted Blazer (Taupe)
    {Place::Feet, 0x46CEFAEC},  // Wingtip Brogues (Black Leather)
};
inline constexpr Piece kJason46[] = {  // Feng Shui
    {Place::Top, 0x14F5B874},  // Short Sleeve Shirt (Black Jacquard)
    {Place::Legs, 0x0E4CE3C3},  // Relaxed Pressed Crease Pants (Black Satin)
    {Place::Feet, 0x115CF667},  // Horsebit Loafers (Black Leather & Silver)
    {Place::Glasses, 0x3AB3994D},  // Round Shades (Gold & Black)
    {Place::Neck, 0x7394658E},  // Classic Cuban Chain (Gold)
    {Place::Wrist, 0xA01E4C13},  // Crowex Octane 'Kaleidoscope' (Gold & Sapphire)
    {Place::Ring, 0x476DA3C3},  // Signet Ring (Gold)
};
inline constexpr Piece kJason47[] = {  // Bucky and Lucia
    {Place::Top, 0x2EB4CF52},  // Quarter Zip Tactical Shirt (Gray Camo)
    {Place::Legs, 0x436606B6},  // Kneepad Utility Cargos (Black Camo)
    {Place::Feet, 0xD7B65029},  // Ankle Cushion Logger Boots (Black Leather)
    {Place::Mask, 0x75549C46},  // Neck Gaiter (Black)
    {Place::Armor, 0x63EEBFA8},  // Body Armor (Black)
};
inline constexpr Piece kJason48[] = {  // Jack Reacher
    {Place::Top, 0x6E7F7BAE},  // Crew Neck T-Shirt (Black)
    {Place::Legs, 0x183FFC97},  // Regular Fit Jeans (Medium Sand Wash)
    {Place::Outer, 0x446DA60C},  // Canvas Chore Jacket (Tan)
    {Place::Feet, 0x0119A2F3},  // Ankle Cushion Logger Boots (Chocolate Brown)
    {Place::Glasses, 0x30860462},  // Double Bar Aviators (Gold & Gray)
    {Place::Neck, 0x7394658E},  // Classic Cuban Chain (Gold)
};
inline constexpr Piece kJason49[] = {  // Hey Lu
    {Place::Top, 0x3B48E5A6},  // Slim Fit Long Sleeve Shirt (Burgundy Satin)
    {Place::Legs, 0x0E4CE3C3},  // Relaxed Pressed Crease Pants (Black Satin)
    {Place::Outer, 0x2E9D4408},  // Single Breasted Blazer (Black)
    {Place::Feet, 0x210438F8},  // Horsebit Loafers (Black Suede)
    {Place::Glasses, 0x063F058E},  // Classic Aviators (Gold & Purple)
    {Place::Neck, 0xE48FD922},  // Fine Curb Chain (Gold)
    {Place::Wrist, 0xC4B12183},  // Crowex Ambassador 'Sprunk' (White Gold & Green)
    {Place::Ring, 0x476DA3C3},  // Signet Ring (Gold)
};
inline constexpr Piece kJason50[] = {  // Arthur Morgan
    {Place::Top, 0x3ED7EC28},  // Twin Pocket Denim Shirt (Light Indigo)
    {Place::Legs, 0x4F02560D},  // Slinger Straight Jeans (Black Overdye)
    {Place::Outer, 0x446DA60C},  // Canvas Chore Jacket (Tan)
    {Place::Feet, 0xD7B65029},  // Ankle Cushion Logger Boots (Black Leather)
    {Place::Hat, 0xB7D93472},  // Genuine Cowboy Hat (Brown Leather)
};
inline constexpr Piece kJason51[] = {  // The Punisher
    {Place::Top, 0xBC75E802},  // Slim Fit Long Sleeve Shirt (Black)
    {Place::Legs, 0x436606B6},  // Kneepad Utility Cargos (Black Camo)
    {Place::Feet, 0xC906E1C8},  // Lightweight Tactical Boots (Black)
};
inline constexpr Piece kJason52[] = {  // spideymasc's fit
    {Place::Top, 0x1DA98913},  // Slim Crew Neck T-Shirt (Black)
    {Place::Legs, 0x51A9C1BE},  // Straight Pressed Crease Pants (Black)
    {Place::Feet, 0xD7B65029},  // Ankle Cushion Logger Boots (Black Leather)
    {Place::Glasses, 0x4DE8A2C7},  // Curved Wrap Shades (Black)
    {Place::Mask, 0x75549C46},  // Neck Gaiter (Black)
    {Place::Armor, 0x63EEBFA8},  // Body Armor (Black)
    {Place::Wrist, 0x8459F6C8},  // Takio Digital Sports Watch (Silver & Black)
};
inline constexpr Piece kJason53[] = {  // KidFrankie3's fit 2
    {Place::Top, 0x27B29C32},  // Cuban Shirt (Black Silk)
    {Place::Top, 0x1DA98913},  // Slim Crew Neck T-Shirt (Black)
    {Place::Legs, 0xAA791C1D},  // Relaxed Pressed Crease Pants (Walnut)
    {Place::Glasses, 0x4F99069E},  // Round Shades (Silver & Black)
    {Place::Wrist, 0xAA794955},  // Takio Digital Watch (Black & Silver)
};
inline constexpr Piece kJason54[] = {  // spideymasc's fit 2
    {Place::Top, 0x31747345},  // Regular Ringer Tank (White)
    {Place::Top, 0x3001EE8C},  // Rib Knit Buttoned Shirt (Ivory)
    {Place::Legs, 0xB0C39BAB},  // Loose Linen Pants (Khaki)
    {Place::Neck, 0xB17D49FB},  // Rope Chain (Silver)
    {Place::Wrist, 0xBD0D6D41},  // Takio Digital Watch (Silver)
};
inline constexpr Piece kJason55[] = {  // KidFrankie3's fit 1
    {Place::Top, 0xBC75E802},  // Slim Fit Long Sleeve Shirt (Black)
    {Place::Legs, 0x51A9C1BE},  // Straight Pressed Crease Pants (Black)
    {Place::Outer, 0x2E9D4408},  // Single Breasted Blazer (Black)
    {Place::Glasses, 0x3AB3994D},  // Round Shades (Gold & Black)
};
inline constexpr Piece kJason56[] = {  // Red Racers
    {Place::Top, 0x31747345},  // Regular Ringer Tank (White)
    {Place::Legs, 0x08E4B12C},  // Worn Leather Jeans (Black)
    {Place::Outer, 0xB0BAB3F2},  // Sponsor Racer Jacket (Red & White)
    {Place::Feet, 0x1875CDFB},  // Hinterland Logger Boots (Black Suede)
    {Place::Glasses, 0xAEC558F3},  // Thick Retro Shades (Clear Tan & Brown)
    {Place::Neck, 0xF454BFE1},  // Classic Curb Chain (Dull Silver)
    {Place::Wrist, 0x4FE62BA4},  // Crowex Octane 'Orca' (Steel & Black)
    {Place::Wrist, 0x2E3412DD},  // Heavy Cuban Link Bracelet (Silver)
};
inline constexpr Piece kJason57[] = {  // Date Night
    {Place::Top, 0x6874DC78},  // Linen Long Sleeve Shirt (White Embroidered)
    {Place::Legs, 0xE3908E4B},  // Relaxed Pressed Crease Pants (Earthy Green)
    {Place::Outer, 0x2520B585},  // Single Breasted Blazer (Earthy Green)
    {Place::Feet, 0x67C03BEE},  // Wingtip Brogues (Rich Olive Leather)
    {Place::Neck, 0x9F53559E},  // Sovereign Pendant (Silver)
};
inline constexpr Piece kJason58[] = {  // Classy in black
    {Place::Top, 0x320F320B},  // Cuban Shirt (Black Lace)
    {Place::Legs, 0xEFCFAED9},  // Relaxed Pressed Crease Pants (Black)
    {Place::Feet, 0xF2180BBE},  // Wingtip Brogues (Black Patent Leather)
};
inline constexpr Piece kJason59[] = {  // Feito no Tedio
    {Place::Top, 0xE630CA6B},  // Bigness Pullover Hoodie (White & Camo Logo)
    {Place::Legs, 0x1D82C0DF},  // Eris Basics Shorts (Black & White)
    {Place::Legs, 0x44DBE88B},  // Eris Origins Leggings (Gray Space Dye Melange)
    {Place::Feet, 0x7EDAF3A2},  // Eris Rook 1 High Origins (White)
    {Place::Mask, 0xE05B6C78},  // 1 Hole Ski Mask (Black Rib Knit)
};
inline constexpr Piece kJason60[] = {  // SaasBee's fit
    {Place::Top, 0x88F3E628},  // Topolski 15 Jersey (Black & Gray)
    {Place::Hat, 0xB825F7B9},  // Didier Sachs Cap (Black)
    {Place::Neck, 0x572082D2},  // Classic Curb Chain (Silver)
};
inline constexpr Outfit kJason[] = {
    {"Leonida Nights", "By @Enel on gtafits.com", kJason0, 4, Summer},
    {"arcticbutch's fit", "By @arcticbutch on gtafits.com", kJason1, 4, Casual | Street},
    {"Urban Elegance", "By @elynfa on gtafits.com", kJason2, 5, Sporty | Summer},
    {"betta_rdr2's fit", "By @betta_rdr2 on gtafits.com", kJason3, 3, Luxury | NightOut},
    {"Downtown Overcast", "By @elynfa on gtafits.com", kJason4, 4, Sporty | Street},
    {"Game Day Duo", "By @witchydollz on gtafits.com", kJason5, 7, Casual | Sporty | Summer},
    {"White & Black", "By @5izt on gtafits.com", kJason6, 5, Luxury | NightOut},
    {"Matching Red", "By @Koltonyo on gtafits.com", kJason7, 7, Sporty | Street},
    {"Street League", "By @Streetfeel on gtafits.com", kJason8, 4, Sporty | Street},
    {"dstqrkey's fit", "By @dstqrkey on gtafits.com", kJason9, 2, Casual | Rock},
    {"Tennis Date", "By @angelies on gtafits.com", kJason10, 6, Sporty | Summer},
    {"notrllysage's fit", "By @notrllysage on gtafits.com", kJason11, 4, Casual | Sporty},
    {"giobiwanx's fit", "By @giobiwanx on gtafits.com", kJason12, 5, Casual | Western},
    {"Fight Club", "By @Redhood on gtafits.com", kJason13, 6, Rock | Summer},
    {"FroggyDoodle's fit", "By @FroggyDoodle on gtafits.com", kJason14, 4, Luxury | NightOut},
    {"Billy Butcher", "By @Mr0utlawed on gtafits.com", kJason15, 4, Rock},
    {"Sicario", "By @Nash8526 on gtafits.com", kJason16, 6, Tactical},
    {"Tactical Covert Ops", "By @x3keanan on gtafits.com", kJason17, 6, Tactical},
    {"Western Vibes", "By @scyto_ on gtafits.com", kJason18, 4, Western},
    {"Off duty", "By @Marina2292 on gtafits.com", kJason19, 6, Casual | Sporty | Street},
    {"Fight Club Vibes", "By @Garuda on gtafits.com", kJason20, 6, Rock},
    {"Mr & Mrs", "By @Koltonyo on gtafits.com", kJason21, 6, Luxury},
    {"Walter White", "By @albert29usa on gtafits.com", kJason22, 4, Luxury},
    {"Supernatural", "By @fekeblackice on gtafits.com", kJason23, 4, Casual | Rock},
    {"Johnny Silverhand", "By @Kratos476tame on gtafits.com", kJason24, 8, Tactical | Rock},
    {"Wild West to Vice City", "By @villanelle on gtafits.com", kJason25, 10, Western},
    {"Jax Teller", "By @bigdoug44 on gtafits.com", kJason26, 4, Casual | Street | Rock},
    {"Logan", "By @albert29usa on gtafits.com", kJason27, 3, Casual | Rock},
    {"The Aristocrat", "By @Taku_669 on gtafits.com", kJason28, 8, Luxury},
    {"Leon S. Kennedy", "By @HalilFurkan on gtafits.com", kJason29, 4, Tactical},
    {"Brian O'Connor", "By @Anderson7040 on gtafits.com", kJason30, 4, Casual | Street},
    {"The Bay Harbor Butcher", "By @Marina2292 on gtafits.com", kJason31, 4, Casual},
    {"Tony Montana", "By @Marinho on gtafits.com", kJason32, 4, Luxury | NightOut | Summer},
    {"Simple Lovely", "By @tretre on gtafits.com", kJason33, 7, Sporty | Street},
    {"Vice City Nights", "By @ReZeX on gtafits.com", kJason34, 3, Luxury | NightOut},
    {"mydadhatesmemes's fit", "By @mydadhatesmemes on gtafits.com", kJason35, 6, Casual},
    {"iLoveCfer's fit 1", "By @iLoveCfer on gtafits.com", kJason36, 4, Luxury | NightOut},
    {"Artistic_Spring9279's fit 1", "By @Artistic_Spring9279 on gtafits.com", kJason37, 4, Tactical},
    {"Intellectual", "By @soysauceuchiha_ on gtafits.com", kJason38, 4, Tactical},
    {"PsychedelicPresident's fit 11", "By @PsychedelicPresident on gtafits.com", kJason39, 5, Casual | Luxury},
    {"Tommy Vercetti", "By @Kratos476tame on gtafits.com", kJason40, 3, Summer},
    {"Tyler Durden", "By @Chatlab on gtafits.com", kJason41, 5, Casual | Rock},
    {"Winter Soldier", "By @fallingundead on gtafits.com", kJason42, 5, Tactical},
    {"Scarface", "By @dophed on gtafits.com", kJason43, 5, Luxury | NightOut},
    {"Summer Beach", "By @demon_dattebayo on gtafits.com", kJason44, 3, Summer},
    {"Kazuma Kiryu", "By @Openedpenny1 on gtafits.com", kJason45, 4, Luxury | NightOut},
    {"Feng Shui", "By @Marina2292 on gtafits.com", kJason46, 7, Luxury | NightOut},
    {"Bucky and Lucia", "By @fallingundead on gtafits.com", kJason47, 5, Tactical},
    {"Jack Reacher", "By @MiB94 on gtafits.com", kJason48, 6, Casual},
    {"Hey Lu", "By @Marina2292 on gtafits.com", kJason49, 8, Luxury | NightOut},
    {"Arthur Morgan", "By @Kratos476tame on gtafits.com", kJason50, 5, Western},
    {"The Punisher", "By @sampaiobr on gtafits.com", kJason51, 3, Tactical},
    {"spideymasc's fit", "By @spideymasc on gtafits.com", kJason52, 7, Tactical},
    {"KidFrankie3's fit 2", "By @KidFrankie3 on gtafits.com", kJason53, 5, Casual | NightOut},
    {"spideymasc's fit 2", "By @spideymasc on gtafits.com", kJason54, 5, Casual | Summer},
    {"KidFrankie3's fit 1", "By @KidFrankie3 on gtafits.com", kJason55, 4, Luxury | NightOut},
    {"Red Racers", "By @bek103745 on gtafits.com", kJason56, 8, Street | Rock},
    {"Date Night", "By @darko.rzv on gtafits.com", kJason57, 5, Luxury | NightOut},
    {"Classy in black", "By @BP44 on gtafits.com", kJason58, 3, Luxury | NightOut},
    {"Feito no Tedio", "By @crx on gtafits.com", kJason59, 5, Sporty | Street},
    {"SaasBee's fit", "By @SaasBee_x on gtafits.com", kJason60, 3, Sporty | Street},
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
inline constexpr Piece kLucia14[] = {  // PLuZArtworks's fit 1
    {Place::Top, 0x69CA091A},  // Rivers 9 Jersey (Bright Teal, Pink & White)
    {Place::Neck, 0xC3A087DC},  // Boxing Glove Pendant (Gold)
    {Place::Wrist, 0x141147A2},  // Bangle Set (Silver)
    {Place::Wrist, 0x6539DB49},  // Interlocking Chain Bracelet (Gold)
};
inline constexpr Piece kLucia15[] = {  // Metalhead
    {Place::Top, 0xEC90AA99},  // Sleeveless Turtleneck Bodysuit (Black)
    {Place::Legs, 0xB348C562},  // Short Sarong (Black)
    {Place::Feet, 0xF3D6736B},  // Knee High Leather Boots (Black Patent Crocodile)
    {Place::Mask, 0x196F5A4F},  // Neck Gaiter (Black)
};
inline constexpr Piece kLucia16[] = {  // necroglow's fit
    {Place::Top, 0x250779E3},  // Worn Casual Shirt (White)
    {Place::Legs, 0x045CC76A},  // Short Cutoffs (Medium Faded Indigo)
    {Place::Feet, 0xBC56A0A0},  // Stitch Detail Cowboy Boots (Snakeskin & Brown Leather)
    {Place::Hat, 0x310C2F19},  // Genuine Cowboy Hat (Brown Leather)
    {Place::Wrist, 0x4FD9D667},  // Braided Leather Bracelet (Walnut)
};
inline constexpr Piece kLucia17[] = {  // Vice City
    {Place::Top, 0xACEE29F6},  // Side & Plunge Cutout Swimsuit (Black Glitter)
    {Place::Legs, 0x5F1195A9},  // Wide Creased Suit Pants (Olive)
    {Place::Feet, 0x9A9A2656},  // H Strap Sandals (Black Leather)
    {Place::Hat, 0x1B90C4AB},  // Fur Bucket Hat (Black)
    {Place::Glasses, 0xC3C3AF5B},  // Oval Shades (Silver & Brown)
};
inline constexpr Piece kLucia18[] = {  // Sicario
    {Place::Top, 0xE7694A4A},  // Slim Crew Neck T-Shirt (Black)
    {Place::Legs, 0x5D8591E7},  // Cuffed Utility Cargos (Black)
    {Place::Hat, 0xE1CD9FB3},  // Army Cap (Black)
    {Place::Mask, 0xF7F13D0F},  // Bandana (Charcoal Gun Paisley)
    {Place::Armor, 0xAA9DECEF},  // Body Armor (Black)
};
inline constexpr Piece kLucia19[] = {  // Tactical Covert Ops
    {Place::Top, 0x24F9B9B8},  // Quarter Zip Tactical Shirt (Gray Camo)
    {Place::Legs, 0xA4189DCF},  // Eris Elite Leggings (Black Space Dye Melange)
    {Place::Feet, 0xBD96D27B},  // Eris Strife 90 (Black Mono)
    {Place::Glasses, 0x8595CA37},  // Octagonal Shades (Black)
    {Place::Mask, 0x196F5A4F},  // Neck Gaiter (Black)
    {Place::Armor, 0xAA9DECEF},  // Body Armor (Black)
};
inline constexpr Piece kLucia20[] = {  // beywonderous's fit
    {Place::Top, 0x54B89827},  // Zip Cropped Bustier (Black Leather)
    {Place::Outer, 0x8F23675E},  // Classic Biker Jacket (Black)
    {Place::Neck, 0xC3A087DC},  // Boxing Glove Pendant (Gold)
};
inline constexpr Piece kLucia21[] = {  // Army, but Hot
    {Place::Top, 0xC0AF643D},  // Long Sleeve Crop Top (Cream Lettuce Edge)
    {Place::Legs, 0x9C0DA76B},  // Pleated Mini Skirt (Gray Olive Plaid)
    {Place::Feet, 0xF3D6736B},  // Knee High Leather Boots (Black Patent Crocodile)
    {Place::Hat, 0x5FAD1B6C},  // Old Army Cap (Earthy Green)
    {Place::Glasses, 0x34D89B60},  // Edgy Cat Eye Shades (Black)
    {Place::Neck, 0x33B535E4},  // Bejeweled Body Chains (Gold)
    {Place::Ring, 0x068C4C99},  // Assorted Thrift Rings (Gold)
};
inline constexpr Piece kLucia22[] = {  // Western Vibes
    {Place::Top, 0x250779E3},  // Worn Casual Shirt (White)
    {Place::Legs, 0xD0E80102},  // Stained Denim Cutoffs (Medium Faded Indigo)
    {Place::Feet, 0xBC56A0A0},  // Stitch Detail Cowboy Boots (Snakeskin & Brown Leather)
    {Place::Hat, 0x6413CE09},  // Mud Club Cap (Slate, Brown & White)
};
inline constexpr Piece kLucia23[] = {  // Off duty
    {Place::Top, 0x8E967C99},  // Twist Halter Top (White)
    {Place::Legs, 0xCAFB753D},  // Bigness Popper Joggers (Rich Olive & White)
    {Place::Glasses, 0x26F77CEF},  // Shooting Glasses (Black & Yellow)
    {Place::Neck, 0x7C29D1B6},  // Fishbone Choker (Gold)
    {Place::Wrist, 0x4A5C93B6},  // B&G Ark Royal Ashore (Rose Gold & Black)
    {Place::Wrist, 0x6539DB49},  // Interlocking Chain Bracelet (Gold)
};
inline constexpr Piece kLucia24[] = {  // Sporty Barbie
    {Place::Top, 0x0DED0891},  // Baddie Zipped Hoodie (Fuchsia)
    {Place::Top, 0x154503DC},  // Square Scoop Sports Bra (Ivory)
    {Place::Legs, 0x7D8EEBA1},  // Baggy Jeans (Blossom Pink)
    {Place::Feet, 0x02C049AC},  // Canvas High Tops (Rose Pink)
};
inline constexpr Piece kLucia25[] = {  // Fight Club Vibes
    {Place::Top, 0xD8D033AB},  // Cross Strap Bikini Top (Ivory Glitter)
    {Place::Legs, 0x00AA9854},  // Ruched Drawstring Skirt (Cream & Black Polka Dot)
    {Place::Outer, 0xCE54D6F0},  // Long Sleeve Shrug (White Lace)
    {Place::Glasses, 0x17EB2CB0},  // Round Rimless Shades (Gold & Brown)
};
inline constexpr Piece kLucia26[] = {  // Mr & Mrs
    {Place::Top, 0xF45EE009},  // One Shoulder Crop Top (Black)
    {Place::Legs, 0xD5FFF6BF},  // Tailored Pencil Skirt (Gray Pinstripe)
    {Place::Feet, 0x03A51574},  // Pointed Toe Court Shoes (Light Pink Leather)
    {Place::Glasses, 0x20786040},  // Oval Cat Eye Shades (Black)
    {Place::Neck, 0x25DEA521},  // Fishbone Choker (Silver)
    {Place::Wrist, 0xECAC6FCE},  // Double Chunky Bangle Set (White Resin)
    {Place::Ring, 0xF800AF82},  // Assorted Thrift Rings (Silver)
};
inline constexpr Piece kLucia27[] = {  // Wild West to Vice City
    {Place::Top, 0x250779E3},  // Worn Casual Shirt (White)
    {Place::Legs, 0x97D1D073},  // Slinger Skinny Jeans (Medium Sand Wash)
    {Place::Outer, 0x0263CEF9},  // Classic Biker Jacket (Brown Distressed Leather)
    {Place::Feet, 0xBC56A0A0},  // Stitch Detail Cowboy Boots (Snakeskin & Brown Leather)
    {Place::Hat, 0x310C2F19},  // Genuine Cowboy Hat (Brown Leather)
    {Place::Mask, 0xF7F13D0F},  // Bandana (Charcoal Gun Paisley)
    {Place::Neck, 0xC3A087DC},  // Boxing Glove Pendant (Gold)
    {Place::Wrist, 0x156574EC},  // Beaded Bracelet Set (Walnut, Ivory & Pearl)
    {Place::Wrist, 0x02693B83},  // Braided Leather Bracelet (Chestnut)
    {Place::Ring, 0x068C4C99},  // Assorted Thrift Rings (Gold)
};
inline constexpr Piece kLucia28[] = {  // Shadow Lady
    {Place::Top, 0xEB28698F},  // Long Sleeve Crop Top (Black)
    {Place::Legs, 0x777C2C02},  // Second-Hand Bootcut Jeans (Medium Sand Wash)
    {Place::Feet, 0xE54125F5},  // Ankle Work Boots (Black Leather)
    {Place::Glasses, 0xFF276B2C},  // Navigators (Black & Yellow)
    {Place::Mask, 0xF7F13D0F},  // Bandana (Charcoal Gun Paisley)
    {Place::Armor, 0xAA9DECEF},  // Body Armor (Black)
};
inline constexpr Piece kLucia29[] = {  // Logan
    {Place::Legs, 0x3E4F39A9},  // Second-Hand Bootcut Jeans (Faded Dark Indigo)
    {Place::Outer, 0x0263CEF9},  // Classic Biker Jacket (Brown Distressed Leather)
    {Place::Feet, 0x08E0AC6F},  // Ankle Cushion Logger Boots (Chestnut Leather)
};
inline constexpr Piece kLucia30[] = {  // Suki
    {Place::Top, 0x5A98B754},  // Paneled Bustier (Lilac)
    {Place::Legs, 0x7D8EEBA1},  // Baggy Jeans (Blossom Pink)
    {Place::Feet, 0x52B9900A},  // Eris Rook 5 High (White & Lilac)
};
inline constexpr Piece kLucia31[] = {  // Spot the trend
    {Place::Dress, 0x09003326},  // Strapless Fitted Jumpsuit (White Crepe)
    {Place::Outer, 0x0B505823},  // Cropped Thick Fur Jacket (Snow Leopard)
    {Place::Feet, 0xABDDBA20},  // Ankle Strap Stilettos (Black Diamanté)
    {Place::Hat, 0x06CE9B27},  // Fur Bucket Hat (Snow Leopard)
    {Place::Glasses, 0x634B5F5B},  // Slim Metal Shades (Gold & Amber)
};
inline constexpr Piece kLucia32[] = {  // LostFrisco's fit 1
    {Place::Top, 0x7C74AF36},  // Orson Keele Pullover Hoodie (White)
    {Place::Legs, 0xA707BD6E},  // Used Baggy Jeans (Black Leather)
    {Place::Feet, 0x078FD908},  // Eris Strife 90 (Cream & Red)
    {Place::Hat, 0xBA12CBEE},  // Rear Tied Headscarf (Magenta Satin)
    {Place::Glasses, 0x306788AD},  // Oval Shades (Silver & Yellow)
    {Place::Ring, 0x068C4C99},  // Assorted Thrift Rings (Gold)
};
inline constexpr Piece kLucia33[] = {  // Purple Queen
    {Place::Top, 0x3F9BF11C},  // Balcony Bikini Top (Lilac Floral)
    {Place::Legs, 0x89000150},  // Pleated Mini Skirt (Blue Plaid)
    {Place::Outer, 0x72879F57},  // Long Sleeve Shrug (Lilac Lace)
    {Place::Feet, 0x1BF9D808},  // Peep Toe Stilettos (Silver & Iridescent Acrylic)
    {Place::Glasses, 0xA695E5F7},  // Slim Metal Shades (Silver & Purple)
    {Place::Neck, 0x33B535E4},  // Bejeweled Body Chains (Gold)
    {Place::Ring, 0xF800AF82},  // Assorted Thrift Rings (Silver)
};
inline constexpr Piece kLucia34[] = {  // ViceRPx's fit 1
    {Place::Top, 0x86094201},  // Long Sleeve Top (Black)
    {Place::Mask, 0x196F5A4F},  // Neck Gaiter (Black)
};
inline constexpr Piece kLucia35[] = {  // Vice City Nights
    {Place::Top, 0x84807AF7},  // Backless Halterneck Top (Black)
    {Place::Legs, 0xB614F943},  // Cargo Mini Skirt (Black)
    {Place::Outer, 0xE31707B1},  // Cropped Thick Fur Jacket (Black)
    {Place::Feet, 0xF3D6736B},  // Knee High Leather Boots (Black Patent Crocodile)
    {Place::Glasses, 0xE9B982D4},  // Donnie's Aviators (Gold & Yellow)
};
inline constexpr Piece kLucia36[] = {  // Jabz_CFC's fit
    {Place::Top, 0x97E3270F},  // One Shoulder Crop Top (White)
    {Place::Legs, 0x4A1303A3},  // Pleated Mini Skirt (Black Pinstripe)
    {Place::Feet, 0xDC3F3DC2},  // Ankle Strap Stilettos (White Leather)
    {Place::Neck, 0xC3A087DC},  // Boxing Glove Pendant (Gold)
};
inline constexpr Piece kLucia37[] = {  // windflowerve's fit 6
    {Place::Top, 0xD8D033AB},  // Cross Strap Bikini Top (Ivory Glitter)
    {Place::Outer, 0xCE54D6F0},  // Long Sleeve Shrug (White Lace)
    {Place::Neck, 0x21679149},  // Bejeweled Body Chains (Silver)
};
inline constexpr Piece kLucia38[] = {  // iLoveCfer's fit 1
    {Place::Top, 0xEC90AA99},  // Sleeveless Turtleneck Bodysuit (Black)
    {Place::Legs, 0x31605944},  // Split Flared Leggings (Black Leather)
    {Place::Glasses, 0x34D89B60},  // Edgy Cat Eye Shades (Black)
    {Place::Wrist, 0x7DF8ABE8},  // Crowex Ambassador (Gold & White)
};
inline constexpr Piece kLucia39[] = {  // Moonprismxx
    {Place::Top, 0xA3D061D4},  // Bigness Bra Top (Black)
    {Place::Legs, 0x1B72FD10},  // Open Denim Cutoffs (Ecru)
    {Place::Feet, 0xF3D6736B},  // Knee High Leather Boots (Black Patent Crocodile)
    {Place::Wrist, 0x887BDC26},  // Bangle Set (Gold)
    {Place::Wrist, 0xB0E82355},  // Dainty Charm Bracelet Set (Rose Gold)
};
inline constexpr Piece kLucia40[] = {  // Artistic_Spring9279's fit 1
    {Place::Top, 0x24F9B9B8},  // Quarter Zip Tactical Shirt (Gray Camo)
    {Place::Feet, 0x572496A3},  // Combat Boots (Black)
    {Place::Hat, 0x79309082},  // Eris Elite Cap (Black)
    {Place::Mask, 0x196F5A4F},  // Neck Gaiter (Black)
    {Place::Armor, 0xAA9DECEF},  // Body Armor (Black)
};
inline constexpr Piece kLucia41[] = {  // otwpetal's fit 1
    {Place::Top, 0x41D225C8},  // Cross Strap Plunge Swimsuit (Leopard Print)
    {Place::Hat, 0x9305FDD5},  // Silk Headscarf (Leopard Print)
    {Place::Neck, 0xC3A087DC},  // Boxing Glove Pendant (Gold)
};
inline constexpr Piece kLucia42[] = {  // batdroun's fit
    {Place::Top, 0xA3D061D4},  // Bigness Bra Top (Black)
    {Place::Legs, 0x5EE07AD3},  // Second-Hand Bootcut Jeans (Bleached Black)
    {Place::Neck, 0xC3A087DC},  // Boxing Glove Pendant (Gold)
};
inline constexpr Piece kLucia43[] = {  // Loutfik_'s fit 4
    {Place::Legs, 0x40F542B0},  // Cutoff Mini Skirt (Faded Gray)
    {Place::Outer, 0x672BA069},  // Imorol Racer Jacket (Black, Orange & Yellow)
    {Place::Feet, 0x1EC345B0},  // SN Knee High Boots (Black Suede)
    {Place::Hat, 0x258122D1},  // Rear Tied Headscarf (Orange Paisley)
    {Place::Glasses, 0x634B5F5B},  // Slim Metal Shades (Gold & Amber)
};
inline constexpr Piece kLucia44[] = {  // PsychedelicPresident's fit 11
    {Place::Top, 0xFF3BCC08},  // Sleeveless Turtleneck Bodysuit (Red)
    {Place::Legs, 0x56CECF54},  // High Waisted Zip Cargos (Gold Satin)
    {Place::Feet, 0x2BEAB321},  // Twisted Strap Stilettos (Pale Gold)
};
inline constexpr Piece kLucia45[] = {  // Tommy Vercetti
    {Place::Top, 0xBB240803},  // Hawaiian Shirt (Teal Palms)
    {Place::Legs, 0x7C1E190C},  // Slinger Skinny Jeans (Medium Faded Indigo)
    {Place::Feet, 0x43ACF15D},  // Basketball Low Tops (Almond & White)
};
inline constexpr Piece kLucia46[] = {  // Feng Shui
    {Place::Top, 0xACEE29F6},  // Side & Plunge Cutout Swimsuit (Black Glitter)
    {Place::Legs, 0xE088AD64},  // Baggy Cargos (Black)
    {Place::Feet, 0xF3D6736B},  // Knee High Leather Boots (Black Patent Crocodile)
    {Place::Glasses, 0xE5C0485B},  // Round Rimless Shades (Gold & Purple)
    {Place::Neck, 0x7C29D1B6},  // Fishbone Choker (Gold)
    {Place::Wrist, 0x4A5C93B6},  // B&G Ark Royal Ashore (Rose Gold & Black)
    {Place::Wrist, 0x6539DB49},  // Interlocking Chain Bracelet (Gold)
};
inline constexpr Piece kLucia47[] = {  // Bucky and Lucia
    {Place::Top, 0x24F9B9B8},  // Quarter Zip Tactical Shirt (Gray Camo)
    {Place::Feet, 0xE54125F5},  // Ankle Work Boots (Black Leather)
    {Place::Mask, 0x196F5A4F},  // Neck Gaiter (Black)
    {Place::Armor, 0xAA9DECEF},  // Body Armor (Black)
};
inline constexpr Piece kLucia48[] = {  // Classy Lucia
    {Place::Top, 0xC0AF643D},  // Long Sleeve Crop Top (Cream Lettuce Edge)
    {Place::Legs, 0x8A9335F6},  // Slinger Skinny Jeans (Raw Indigo)
    {Place::Feet, 0xD789BACE},  // SN Knee High Boots (Brown Suede)
    {Place::Wrist, 0x7DF8ABE8},  // Crowex Ambassador (Gold & White)
    {Place::Wrist, 0x3EC38D8F},  // Dainty Charm Bracelet Set (Gold)
};
inline constexpr Piece kLucia49[] = {  // Hey Lu
    {Place::Top, 0x2E253F6E},  // Cross Front Halter Bra Top (Black Satin)
    {Place::Legs, 0xDF709AA2},  // High Split Maxi Skirt (Black Satin)
    {Place::Outer, 0xD2F83DFF},  // Single Breasted Blazer (Black)
    {Place::Feet, 0xC9441E43},  // Knee High Leather Boots (Burgundy)
    {Place::Glasses, 0xE5C0485B},  // Round Rimless Shades (Gold & Purple)
    {Place::Wrist, 0x4A5C93B6},  // B&G Ark Royal Ashore (Rose Gold & Black)
    {Place::Wrist, 0x3EC38D8F},  // Dainty Charm Bracelet Set (Gold)
};
inline constexpr Piece kLucia50[] = {  // E-girl Vibes
    {Place::Top, 0x3F9BF11C},  // Balcony Bikini Top (Lilac Floral)
    {Place::Legs, 0x89000150},  // Pleated Mini Skirt (Blue Plaid)
    {Place::Outer, 0x72879F57},  // Long Sleeve Shrug (Lilac Lace)
    {Place::Feet, 0x1BF9D808},  // Peep Toe Stilettos (Silver & Iridescent Acrylic)
    {Place::Glasses, 0xA695E5F7},  // Slim Metal Shades (Silver & Purple)
    {Place::Neck, 0x33B535E4},  // Bejeweled Body Chains (Gold)
    {Place::Ring, 0xF800AF82},  // Assorted Thrift Rings (Silver)
};
inline constexpr Piece kLucia51[] = {  // Game Day
    {Place::Top, 0xB96F5915},  // San Fierro Football Sweatshirt (Faded Gray Heather Melange)
    {Place::Legs, 0x51D612F9},  // Pleated Mini Skirt (White)
    {Place::Feet, 0xC9441E43},  // Knee High Leather Boots (Burgundy)
    {Place::Glasses, 0x34D89B60},  // Edgy Cat Eye Shades (Black)
    {Place::Neck, 0x94BC036D},  // Small Double Pendant (Black & Silver)
    {Place::Ring, 0xF800AF82},  // Assorted Thrift Rings (Silver)
};
inline constexpr Piece kLucia52[] = {  // notrllysage's fit 2
    {Place::Top, 0xF2A9DC15},  // Stacha Bikini Top (Black & White Velvet)
    {Place::Legs, 0x5EE07AD3},  // Second-Hand Bootcut Jeans (Bleached Black)
    {Place::Outer, 0x7BFEB245},  // Long Sleeve Shrug (Black)
    {Place::Hat, 0x9305FDD5},  // Silk Headscarf (Leopard Print)
    {Place::Neck, 0x21679149},  // Bejeweled Body Chains (Silver)
};
inline constexpr Piece kLucia53[] = {  // gemothy's fit 2
    {Place::Top, 0x49B92D9F},  // Bigness Bra Top (White)
    {Place::Legs, 0xAE5DBC02},  // Bigness Popper Joggers (White & Black)
    {Place::Feet, 0xBCF8EAAE},  // Weathered Eris Rise Low (Warm Gray & White)
    {Place::Neck, 0x50D7B98A},  // Double Chain Necklace (Silver)
    {Place::Wrist, 0x9C5E55C1},  // Takio Digital Watch (Silver)
    {Place::Ring, 0xF800AF82},  // Assorted Thrift Rings (Silver)
};
inline constexpr Piece kLucia54[] = {  // KidFrankie3's fit 2
    {Place::Top, 0xE7694A4A},  // Slim Crew Neck T-Shirt (Black)
    {Place::Legs, 0xD88C531C},  // Slinger Skinny Jeans (Black Overdye)
    {Place::Glasses, 0xC3C3AF5B},  // Oval Shades (Silver & Brown)
    {Place::Wrist, 0x887BDC26},  // Bangle Set (Gold)
};
inline constexpr Piece kLucia55[] = {  // KidFrankie3's fit 1
    {Place::Top, 0x2E253F6E},  // Cross Front Halter Bra Top (Black Satin)
    {Place::Legs, 0xDF709AA2},  // High Split Maxi Skirt (Black Satin)
    {Place::Outer, 0xD2F83DFF},  // Single Breasted Blazer (Black)
    {Place::Glasses, 0x0BA6B013},  // Slim Metal Shades (Gold & Brown)
};
inline constexpr Piece kLucia56[] = {  // brown1__'s fit 7
    {Place::Top, 0xF92F9309},  // Long Sleeve Satin Blouse (White)
    {Place::Legs, 0x6393B674},  // Pleated Mini Skirt (Black)
    {Place::Feet, 0xF3D6736B},  // Knee High Leather Boots (Black Patent Crocodile)
    {Place::Glasses, 0x20786040},  // Oval Cat Eye Shades (Black)
};
inline constexpr Piece kLucia57[] = {  // Red Racers
    {Place::Top, 0xCD418E98},  // Thin Strap Cropped Tank (White)
    {Place::Legs, 0xE1881F42},  // Split Flared Leggings (White Leather)
    {Place::Outer, 0xA20A9626},  // Cloax Racer Jacket (Red & White)
    {Place::Feet, 0x57091078},  // Ankle Strap Stilettos (Light Pink Leather & Gold)
    {Place::Glasses, 0x818F14D4},  // Octagonal Shades (Sandstone & Brown)
    {Place::Wrist, 0xA9B46385},  // Double Chain Identity Bracelet (Silver)
};
inline constexpr Piece kLucia58[] = {  // brown1__'s fit 5
    {Place::Top, 0xFF3BCC08},  // Sleeveless Turtleneck Bodysuit (Red)
    {Place::Legs, 0xDF8DAE75},  // Baggy Jeans (Two-Tone Indigo)
    {Place::Feet, 0xC9441E43},  // Knee High Leather Boots (Burgundy)
    {Place::Glasses, 0x34D89B60},  // Edgy Cat Eye Shades (Black)
    {Place::Wrist, 0x887BDC26},  // Bangle Set (Gold)
};
inline constexpr Piece kLucia59[] = {  // Date Night
    {Place::Top, 0xFA77580B},  // Cross Front Halter Bra Top (Olive Rhinestone)
    {Place::Legs, 0x169288E9},  // High Split Maxi Skirt (Rich Olive Rhinestone)
    {Place::Feet, 0xE4E0AC2D},  // Ankle Strap Stilettos (Light Pink Leather)
    {Place::Wrist, 0x887BDC26},  // Bangle Set (Gold)
};
inline constexpr Piece kLucia60[] = {  // Classy in black
    {Place::Top, 0xEC90AA99},  // Sleeveless Turtleneck Bodysuit (Black)
    {Place::Legs, 0xD7E4213A},  // Pressed Crease Chino Shorts (Black)
    {Place::Feet, 0xF3D6736B},  // Knee High Leather Boots (Black Patent Crocodile)
    {Place::Glasses, 0x973C3086},  // XL Curved Square Shades (Black)
};
inline constexpr Piece kLucia61[] = {  // Baarus_Sama's fit
    {Place::Top, 0xACEE29F6},  // Side & Plunge Cutout Swimsuit (Black Glitter)
    {Place::Outer, 0x7BDCC9CB},  // Nagasaki Racer Jacket (Black, White & Blue)
    {Place::Feet, 0xF3D6736B},  // Knee High Leather Boots (Black Patent Crocodile)
    {Place::Glasses, 0xE460C7DD},  // Wraparound Shades (Black & Blue)
    {Place::Neck, 0xC3A087DC},  // Boxing Glove Pendant (Gold)
};
inline constexpr Piece kLucia62[] = {  // Glossy
    {Place::Top, 0x4FD5CABD},  // Square Micro Bikini Top (Ivory Glitter)
    {Place::Legs, 0x51009D31},  // Fitted Mini Skirt (Ivory Glitter)
    {Place::Feet, 0x52763997},  // Pearl Block Heel Sandals (Almond)
    {Place::Neck, 0x33B535E4},  // Bejeweled Body Chains (Gold)
    {Place::Wrist, 0x6539DB49},  // Interlocking Chain Bracelet (Gold)
};
inline constexpr Piece kLucia63[] = {  // xbanksiex's fit
    {Place::Top, 0x3FD9A92B},  // Deep Halterneck Top (Black Oil Slick)
    {Place::Legs, 0x91E61F50},  // Laced Latex Pants (Black)
    {Place::Feet, 0xF3D6736B},  // Knee High Leather Boots (Black Patent Crocodile)
    {Place::Glasses, 0x20786040},  // Oval Cat Eye Shades (Black)
    {Place::Neck, 0x94BC036D},  // Small Double Pendant (Black & Silver)
};
inline constexpr Outfit kLucia[] = {
    {"ViceCityBaddie's fit", "By @ViceCityBaddie on gtafits.com", kLucia0, 3, Casual | Summer},
    {"Casual", "By @DunksFentDealer on gtafits.com", kLucia1, 7, Casual | Sporty},
    {"90s Hip Hop", "By @scyto_ on gtafits.com", kLucia2, 7, Sporty | Street},
    {"Urban Elegance", "By @elynfa on gtafits.com", kLucia3, 5, Sporty},
    {"Downtown Overcast", "By @elynfa on gtafits.com", kLucia4, 5, Sporty | Street},
    {"Leopard Chic", "By @nate5977 on gtafits.com", kLucia5, 4, NightOut},
    {"Game Day Duo", "By @witchydollz on gtafits.com", kLucia6, 6, Sporty},
    {"White & Black", "By @5izt on gtafits.com", kLucia7, 3, Luxury | NightOut},
    {"Orange Racing", "By @pleasekeys on gtafits.com", kLucia8, 6, Street | Rock},
    {"Urban Baddie", "By @smerfeta on gtafits.com", kLucia9, 4, Street},
    {"Matching Red", "By @Koltonyo on gtafits.com", kLucia10, 6, Street | Rock},
    {"Tennis Date", "By @angelies on gtafits.com", kLucia11, 7, Sporty},
    {"notrllysage's fit", "By @notrllysage on gtafits.com", kLucia12, 4, Casual | Street},
    {"Sports Fan", "By @Lyre on gtafits.com", kLucia13, 4, Sporty | Street},
    {"PLuZArtworks's fit 1", "By @Pluz on gtafits.com", kLucia14, 4, Sporty | Street},
    {"Metalhead", "By @Harperwyntr on gtafits.com", kLucia15, 4, NightOut | Rock},
    {"necroglow's fit", "By @necroglow on gtafits.com", kLucia16, 5, Western | Summer},
    {"Vice City", "By @rod on gtafits.com", kLucia17, 5, NightOut},
    {"Sicario", "By @Nash8526 on gtafits.com", kLucia18, 5, Tactical},
    {"Tactical Covert Ops", "By @x3keanan on gtafits.com", kLucia19, 6, Tactical},
    {"beywonderous's fit", "By @beywonderous on gtafits.com", kLucia20, 3, NightOut | Rock},
    {"Army, but Hot", "By @Koltonyo on gtafits.com", kLucia21, 7, Tactical},
    {"Western Vibes", "By @scyto_ on gtafits.com", kLucia22, 4, Casual | Western},
    {"Off duty", "By @Marina2292 on gtafits.com", kLucia23, 6, Casual | Sporty},
    {"Sporty Barbie", "By @ivysaurr on gtafits.com", kLucia24, 4, Sporty | Street},
    {"Fight Club Vibes", "By @Garuda on gtafits.com", kLucia25, 4, Summer},
    {"Mr & Mrs", "By @Koltonyo on gtafits.com", kLucia26, 7, Luxury},
    {"Wild West to Vice City", "By @villanelle on gtafits.com", kLucia27, 10, Western | Rock},
    {"Shadow Lady", "By @Taku_669 on gtafits.com", kLucia28, 6, Casual | Tactical},
    {"Logan", "By @albert29usa on gtafits.com", kLucia29, 3, Casual | Rock},
    {"Suki", "By @Anderson7040 on gtafits.com", kLucia30, 3, Street},
    {"Spot the trend", "By @Bernard on gtafits.com", kLucia31, 5, Luxury | NightOut},
    {"LostFrisco's fit 1", "By @LostFrisco on gtafits.com", kLucia32, 6, Street},
    {"Purple Queen", "By @Grohnj01 on gtafits.com", kLucia33, 7, NightOut},
    {"ViceRPx's fit 1", "By @ViceRPx on gtafits.com", kLucia34, 2, Casual},
    {"Vice City Nights", "By @ReZeX on gtafits.com", kLucia35, 5, NightOut},
    {"Jabz_CFC's fit", "By @Jabz_CFC on gtafits.com", kLucia36, 4, Luxury | NightOut},
    {"windflowerve's fit 6", "By @windflowerve on gtafits.com", kLucia37, 3, Summer},
    {"iLoveCfer's fit 1", "By @iLoveCfer on gtafits.com", kLucia38, 4, Luxury},
    {"Moonprismxx", "By @moonprismxx on gtafits.com", kLucia39, 5, Casual | Summer},
    {"Artistic_Spring9279's fit 1", "By @Artistic_Spring9279 on gtafits.com", kLucia40, 5, Tactical},
    {"otwpetal's fit 1", "By @editedby on gtafits.com", kLucia41, 3, Summer},
    {"batdroun's fit", "By @batdroun on gtafits.com", kLucia42, 3, Casual | Street},
    {"Loutfik_'s fit 4", "By @Loutfik_ on gtafits.com", kLucia43, 5, Street | Rock},
    {"PsychedelicPresident's fit 11", "By @PsychedelicPresident on gtafits.com", kLucia44, 3, Luxury | NightOut},
    {"Tommy Vercetti", "By @Kratos476tame on gtafits.com", kLucia45, 3, Casual | Summer},
    {"Feng Shui", "By @Marina2292 on gtafits.com", kLucia46, 7, Street},
    {"Bucky and Lucia", "By @fallingundead on gtafits.com", kLucia47, 4, Tactical},
    {"Classy Lucia", "By @MiB94 on gtafits.com", kLucia48, 5, Casual | Luxury},
    {"Hey Lu", "By @Marina2292 on gtafits.com", kLucia49, 7, Luxury | NightOut},
    {"E-girl Vibes", "By @fallingundead on gtafits.com", kLucia50, 7, Street},
    {"Game Day", "By @Koltonyo on gtafits.com", kLucia51, 6, Sporty},
    {"notrllysage's fit 2", "By @notrllysage on gtafits.com", kLucia52, 5, Street},
    {"gemothy's fit 2", "By @gemothy on gtafits.com", kLucia53, 6, Sporty | Street},
    {"KidFrankie3's fit 2", "By @KidFrankie3 on gtafits.com", kLucia54, 4, Casual},
    {"KidFrankie3's fit 1", "By @KidFrankie3 on gtafits.com", kLucia55, 4, Luxury | NightOut},
    {"brown1__'s fit 7", "By @brown1__ on gtafits.com", kLucia56, 4, Luxury},
    {"Red Racers", "By @bek103745 on gtafits.com", kLucia57, 6, Rock},
    {"brown1__'s fit 5", "By @brown1__ on gtafits.com", kLucia58, 5, Casual},
    {"Date Night", "By @darko.rzv on gtafits.com", kLucia59, 4, Luxury | NightOut},
    {"Classy in black", "By @BP44 on gtafits.com", kLucia60, 4, Luxury | NightOut},
    {"Baarus_Sama's fit", "By @Baarus_Sama on gtafits.com", kLucia61, 5, Street | Rock},
    {"Glossy", "By @Purpleorchiid on gtafits.com", kLucia62, 5, NightOut | Summer},
    {"xbanksiex's fit", "By @xbanksiex on gtafits.com", kLucia63, 5, NightOut | Rock},
};

}  // namespace outfits
