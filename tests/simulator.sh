#!/usr/bin/env bash
# Runs the trainer in ViceHook's plugin simulator (SDK/sim in its release zip), without the game.
# usage: tests/simulator.sh <path to vhsim.exe>
cd "$(dirname "$0")/.." || exit 2
sim="$1"; plugin="dist/NeonTrainer.asi"; out="$(mktemp -d)"
F4="--key F4"; UP="--key 0x68"; DOWN="--key 0x62"; LEFT="--key 0x64"; RIGHT="--key 0x66"; OK="--key 0x65"; BACK="--key 0x60"
# A simulator that also dresses the player, makes peds and has a mouse sets SIM_BODY (1 or 0, the gender in the clothing keys). In the stock one nobody wears anything.
dressed() { [ -n "$SIM_BODY" ] && run "$@"; }
bare() { [ -z "$SIM_BODY" ] && run "$@"; }
run() {
    local name="$1"; shift
    mkdir "$out/$name"; cp "$plugin" "$out/$name/"  # each in its own folder: the trainer keeps its settings beside itself
    [ -n "$kept" ] && printf '%b' "$kept" >"$out/$name/NeonTrainer.settings.ini"
    if timeout 50 "$sim" "$out/$name/NeonTrainer.asi" --quiet --result PLAYER_PED_ID=7 --result GET_ENTITY_MAX_HEALTH=200 --result DOES_ENTITY_EXIST=1 \
        --result GET_MAX_WANTED_LEVEL=6 "$@" >"$out/$name.log" 2>&1 </dev/null; then echo "ok   $name" >"$out/$name.res"
    else { echo "FAIL $name"; tail -15 "$out/$name.log" | cut -c1-200; } >"$out/$name.res"; fi
}
player="$F4 $OK"; fill="$player $DOWN $DOWN $OK"; stars="$player $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN"; clothes="$player $DOWN $DOWN $DOWN $OK"; hair="$player $DOWN $DOWN $DOWN $DOWN $OK"; three="$RIGHT $RIGHT $RIGHT"; vehicle="$F4 $DOWN $DOWN $OK"; teleport="$F4 $DOWN $DOWN $DOWN $OK"; world="$F4 $DOWN $DOWN $DOWN $DOWN $OK"; guards="$F4 $UP $UP $OK"; settings="$F4 $UP $OK"
driving="--result GET_VEHICLE_PED_IS_USING=9 --result GET_PED_IN_VEHICLE_SEAT=7"; alive="--result GET_ENTITY_HEALTH=200"

run load --expect "toast: Neon Trainer loaded" &
run open $F4 --expect "text: Neon Trainer" --expect "text: Health, police, money and movement" &
run closed --expect-not "text: Neon Trainer" &
run closes $F4 $BACK --ticks 1 --expect "text: Neon Trainer" &
run scroll $player $UP --ticks 2 --expect "text: Invisible" --expect "text: 16 / 16" &
run god_on $player $OK --ticks 2 --expect "SET_ENTITY_INVINCIBLE(7, 0, 1" &
run god_off $player $OK $OK --expect "SET_ENTITY_INVINCIBLE(7, 0, 0" &
run heal $player $DOWN $OK --ticks 2 --expect "SET_ENTITY_HEALTH(7, 0, 200," --expect "toast: Healed" &
run never_wanted $player $DOWN $DOWN $DOWN $DOWN $DOWN $OK --ticks 2 --expect "SET_MAX_WANTED_LEVEL(0)" &
run stars_6 $stars $three $three $OK --result GET_PLAYER_WANTED_LEVEL=6 --ticks 200 --expect "_SET_MAX_WANTED_LEVEL_2(20000)" --expect "VI_RAISE_PLAYER_WANTED_LEVEL(7, 0, 6)" --expect "toast: Wanted level: 6" &
run stars_3 $stars $three $OK --result GET_PLAYER_WANTED_LEVEL=3 --ticks 200 --expect "SET_MAX_WANTED_LEVEL(3)" --expect "SET_MAX_WANTED_LEVEL(6)" --expect "toast: Wanted level: 3" &
run stars_down $stars $three $LEFT $OK --result GET_PLAYER_WANTED_LEVEL=2 --ticks 200 --expect "toast: Wanted level: 2" &
wait
run stars_mismatch $stars $three $three $OK --result GET_PLAYER_WANTED_LEVEL=5 --ticks 200 --expect "Asked for 6 stars, the game gave 5" &
run stars_refused $stars $three $OK --ticks 200 --expect "No stars" --expect "SET_MAX_WANTED_LEVEL(6)" &
run stars_clear $stars $OK --ticks 5 --expect "Wanted level cleared" --expect-not "VI_RAISE" &
run heat $stars $DOWN $OK --ticks 20 --expect "called gameFieldGet" &
run heat_stars $stars $DOWN $OK --result GET_PLAYER_WANTED_LEVEL=3 --ticks 20 --expect-not "called gameFieldGet" &
run cash $stars $DOWN $DOWN $OK --ticks 60 --expect "called moneyAdd" --expect "toast: Wallet +" &
run cash_remove $stars $DOWN $DOWN $DOWN $OK --ticks 60 --expect "text: Remove \$50,000" --expect "Your wallet is empty" --expect-not "called moneyAdd" &
run zombix $fill $DOWN $OK --ticks 30 --expect "called itemCount" --expect "Zombix: needs game version 1.0.2.1" &
run adrenaline $fill $DOWN $DOWN $OK --ticks 5 --expect "called itemCount" --expect "Adrenaline: needs game version 1.0.2.1" &
run ammo_none $fill $DOWN $DOWN $DOWN $OK --ticks 30 --expect "Ammo: no gun to fill" --expect-not "SET_PED_AMMO_BY_TYPE" &
run ammo $fill $DOWN $DOWN $DOWN $OK --result HAS_PED_GOT_WEAPON=1 --result GET_PED_AMMO_TYPE_FROM_WEAPON=5 --ticks 30 --expect "toast: Ammo: " &
run armor_none $fill $DOWN $DOWN $DOWN $DOWN $OK --ticks 60 --expect "Armor: put on body armor first" --expect-not "VI_SET_PED_VITAL" &
run armor $fill $DOWN $DOWN $DOWN $DOWN $OK --result VI_GET_PED_VITAL_MAX=150.0 --ticks 20 --expect "VI_SET_PED_VITAL(7, 0, " --expect "Armor: full" &
run focus $fill $UP $OK --result IS_SPECIAL_ABILITY_ENABLED=1 --ticks 5 --expect "VI_CHARGE_SPECIAL_ABILITY" --expect "Focus: full" &
run focus_on $player $UP $UP $UP $OK --result IS_SPECIAL_ABILITY_ENABLED=1 --ticks 60 --expect "VI_CHARGE_SPECIAL_ABILITY" &
run focus_locked $player $UP $UP $UP $OK --ticks 60 --expect "IS_SPECIAL_ABILITY_ENABLED" --expect-not "VI_CHARGE_SPECIAL_ABILITY" &
run fill_all $fill $OK --ticks 120 --expect "SET_ENTITY_HEALTH(7, 0, 200," --expect "Ammo: no gun" --expect "Armor: put on" --expect "Focus: not unlocked" --expect "toast: The rest is full" &
wait
bare clothes_none $clothes $OK --ticks 5 --expect "Your look can't be changed now" --expect-not "called pedWornRemove" &
bare clothes_style $clothes $DOWN $OK $DOWN $DOWN $DOWN $OK --ticks 5 --expect "text: Random by style" --expect "text: Suits, silk and heels" --expect "Your look can't be changed now" &
bare clothes_all $clothes $DOWN $DOWN $DOWN $OK --ticks 5 --expect "text: Anything from the game's clothes" --expect "Your look can't be changed now" &
run clothes_own $clothes $DOWN $DOWN $DOWN $DOWN $OK --ticks 5 --expect "This is your own look" --expect-not "called outfitApply" &
run clothes_list $clothes $UP $OK --ticks 2 --expect "text: Lucia's outfits" --expect "text: Leopard Chic" --expect "text: 1 / 64" &
bare hair_none $hair $OK --ticks 5 --expect "text: A new hairstyle and color" --expect "Your look can't be changed now" --expect-not "called pedWornRemove" &
run hair_styles $hair $DOWN $DOWN $OK --ticks 2 --expect "text: Lucia's hairstyles" --expect "text: 90s Beachy Waves" --expect "text: 1 / 102" &
run hair_colors $hair $DOWN $DOWN $DOWN $OK --ticks 2 --expect "text: Hair color" --expect "text: Ash Blonde" --expect "text: 1 / 76" &
run beards $hair $DOWN $DOWN $DOWN $DOWN $OK --ticks 2 --expect "text: Clean shaven" --expect "text: 1 / 44" &
run beard_colors $hair $DOWN $DOWN $DOWN $DOWN $DOWN $OK --ticks 2 --expect "text: Beard color" --expect "text: 1 / 16" &
run hair_undo $hair $UP $UP $UP $OK --ticks 5 --expect "This is your own look" --expect-not "called outfitApply" &
run weapons $F4 $DOWN $OK $OK --ticks 40 --expect "called giveWeapon" --expect "weapons given" &
dressed jason_own $clothes $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $OK $OK --result GET_ENTITY_MODEL=-292211827658082467 --ticks 60 --expect "toast: Wearing: " --expect-not "only fits" &
dressed jason_other $clothes $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $OK $OK --result GET_ENTITY_MODEL=-292211827658082467 --ticks 60 --expect "This one only fits Lucia" &
dressed lucia_own $clothes $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $OK $OK --result GET_ENTITY_MODEL=7715711471892928598 --ticks 60 --expect "toast: Wearing: " --expect-not "only fits" &
dressed lucia_other $clothes $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $DOWN $OK $OK --result GET_ENTITY_MODEL=7715711471892928598 --ticks 60 --expect "This one only fits Jason" &
run wanted $vehicle $DOWN $OK --ticks 2 --expect "text: Randy's wish list" --expect "text: All 22 cars on his board" &
run randy $vehicle $DOWN $OK $OK $UP $OK --ticks 3 --expect "text: 22 / 22" --expect "text: Truffade Thrax" --expect "called spawnVehicle" &
run wyman $vehicle $DOWN $OK $DOWN $OK $DOWN $OK --ticks 3 --expect "text: 2 / 5" --expect "text: '67 Transgressor" --expect "called spawnVehicle" &
run moses $vehicle $DOWN $OK $DOWN $DOWN $OK $UP $OK --ticks 3 --expect "text: 7 / 7" --expect "text: Western Nightblade" --expect "called spawnVehicle" &
run track $vehicle $DOWN $DOWN $OK --result GET_VEHICLE_PED_IS_USING=9 --ticks 2 --expect "called mapMarkerAddForEntity" &
run track_none $vehicle $DOWN $DOWN $OK --ticks 2 --expect "Not in a vehicle" --expect-not "called mapMarkerAddForEntity" &
run spawn $vehicle $OK $DOWN $DOWN $OK $OK --ticks 3 --expect "called spawnVehicle" &
run car_names $vehicle $OK $DOWN $DOWN $OK --ticks 2 --expect "text: Cars: classic" --expect "text: Impaler 6" --expect "text: Enter: select" &
run boost $vehicle $UP $UP $UP $OK --key 0x69 --result GET_VEHICLE_PED_IS_USING=9 --result GET_FRAME_TIME=0.05 --ticks 5 --expect "SET_VEHICLE_FORWARD_SPEED(9, 0, " &
run boost_top $vehicle $UP $UP $UP $OK --key 0x69 --result GET_VEHICLE_PED_IS_USING=9 --result GET_FRAME_TIME=0.05 --result GET_ENTITY_SPEED=95.0 --ticks 5 --expect "GET_ENTITY_SPEED" --expect-not "SET_VEHICLE_FORWARD_SPEED" &
run slow_motion $world $UP $OK --ticks 2 --expect "SET_TIME_SCALE" --expect "toast: Slow motion" &
run repair_none $vehicle $DOWN $DOWN $DOWN $DOWN $OK --ticks 2 --expect "Not in a vehicle" &
run repair $vehicle $DOWN $DOWN $DOWN $DOWN $OK --result GET_VEHICLE_PED_IS_USING=9 --ticks 2 --expect "SET_VEHICLE_FIXED(9, 0)" &
run no_waypoint $teleport $OK --ticks 2 --expect "Set a waypoint" &
run place $teleport $DOWN $DOWN $OK $OK --result HAS_COLLISION_LOADED_AROUND_ENTITY=1 --ticks 90 --expect "FREEZE_ENTITY_POSITION(7, 0, 0)" --expect "Teleported: " &
run weather $world $OK $DOWN $OK --ticks 2 --expect "SET_WEATHER_TYPE" --expect "toast: Weather: Sunny" &
run drive_none $vehicle $UP $UP $OK $OK --ticks 3 --expect "Set a waypoint on the map first" --expect-not "TASK_VEHICLE" &
run drive_walk $vehicle $UP $UP $OK $OK --result IS_WAYPOINT_ACTIVE=1 --ticks 3 --expect "Sit at the wheel" --expect-not "TASK_VEHICLE" &
run drive $vehicle $UP $UP $OK $OK $driving --result IS_WAYPOINT_ACTIVE=1 --result _GET_WAYPOINT_COORDS=900.0,0,0 --ticks 3 --expect "TASK_VEHICLE_DRIVE_WANDER(7, 0, 9" --expect "Driving to the waypoint" &
run drive_arrived $vehicle $UP $UP $OK $OK $driving --result IS_WAYPOINT_ACTIVE=1 --ticks 5 --expect "You have arrived" --expect "CLEAR_PED_TASKS(7, 0, 0, 0)" &
run drive_boat $vehicle $UP $UP $OK $OK $driving --result IS_WAYPOINT_ACTIVE=1 --result IS_THIS_MODEL_A_BOAT=1 --ticks 5 --expect "Only on the road" --expect-not "TASK_VEHICLE" &
run cruise $vehicle $UP $UP $OK $DOWN $OK $driving --ticks 3 --expect "TASK_VEHICLE_DRIVE_WANDER(7, 0, 9" --expect "Cruising around" &
run drive_stop $vehicle $UP $UP $OK $DOWN $OK $DOWN $DOWN $OK $driving --ticks 3 --expect "Auto-drive off" --expect "CLEAR_PED_TASKS(7" &
run save_no_car $vehicle $UP $OK $OK --ticks 3 --expect "Not in a vehicle" &
run save_car $vehicle $UP $OK $OK --result GET_VEHICLE_PED_IS_USING=9 --result GET_ENTITY_MODEL=4253210862246962547 --ticks 3 --expect "called getVehicleParts" --expect "toast: Saved: Ambulance" --expect "text: Delete one" &
kept='[Favorite cars]\n1=My car|732510A7BE70063B|22000000,33000000\n' dressed saved_car $vehicle $UP $OK $DOWN $DOWN $OK --ticks 60 --expect "text: My car" --expect "called spawnVehicle" --expect "called addVehiclePart" &
kept='[Favorite cars]\n1=My car|732510A7BE70063B|22000000\n' run delete_car $vehicle $UP $OK $DOWN $OK $OK --ticks 3 --expect "Deleted: My car" --expect "text: Nothing saved" &
kept='[Favorite cars]\n1=Bad|123|\n2=|\n3=x\n' run damaged_file $vehicle $UP $OK --ticks 3 --expect "text: 1 / 1" &
wait
dressed guard $guards $OK $alive --ticks 5 --expect "called spawnPed" --expect "SET_PED_AS_GROUP_MEMBER(" --expect "called giveWeapon" --expect "toast: Bodyguard 1 is with you" &
dressed guard_follows $guards $OK $alive --seconds 1 --expect "TASK_FOLLOW_TO_OFFSET_OF_ENTITY(" &
dressed guard_down $guards $OK --seconds 1 --expect "A bodyguard is down" &
SIM_FOE=1 dressed guard_fights $guards $OK $alive --result IS_PED_IN_COMBAT=1 --seconds 1 --expect "TASK_COMBAT_PED(99, 0, 55" &
dressed guard_most $guards $OK $OK $OK $OK $OK $OK $OK $alive --ticks 5 --expect "Six bodyguards is the most" &
dressed guard_home $guards $OK $UP $OK $alive --ticks 5 --expect "Your bodyguards went home" --expect "DELETE_PED" &
run guard_nobody $guards $UP $OK --ticks 5 --expect "You have no bodyguards" &
run guard_weapon $guards $DOWN $DOWN $OK $DOWN $OK --ticks 5 --expect "New bodyguards come with: Kozlov KZ-59" &
kept='[Settings]\nGod mode=1\nFast run=1\nMouse control=0\n' run remembered --ticks 5 --expect "Still on from last time: God mode, Fast run" --expect "SET_ENTITY_INVINCIBLE(7, 0, 1" &
kept='[Settings]\nRemember my settings=0\nGod mode=1\n' run not_remembered --ticks 5 --expect-not "Still on" --expect-not "SET_ENTITY_INVINCIBLE" &
run settings_page $settings --ticks 2 --expect "text: Mouse control" --expect "text: Remember my settings" --expect "called blockGameInput" &
run mouse_off $settings $OK $OK $OK --ticks 2 --expect "text: Mouse control" &
# The mouse: x, y in the menu's pixels, buttons and wheel, one a frame
home="200,117,0,0;200,117,1,0;200,117,0,0"
SIM_MOUSE="$home" dressed mouse_open $F4 --ticks 5 --expect "text: God mode" &
SIM_MOUSE="$home;200,151,0,0;200,151,1,0;200,151,0,0" dressed mouse_heal $F4 --ticks 10 --expect "toast: Healed" --expect "called drawPoly" &
SIM_MOUSE="$home;277,321,0,0;277,321,1,0;277,321,0,0" dressed mouse_stars $F4 --result GET_PLAYER_WANTED_LEVEL=3 --ticks 200 --expect "VI_RAISE_PLAYER_WANTED_LEVEL(7, 0, 3)" --expect "toast: Wanted level: 3" &
SIM_MOUSE="$home;200,117,0,-360" dressed mouse_wheel $F4 --ticks 8 --expect "text: Super jump" --expect "text: 4 / 16" &
SIM_MOUSE="$home;200,117,2,0;200,151,0,0;200,151,1,0;200,151,0,0" dressed mouse_back $F4 --ticks 10 --expect "text: Give all weapons" &
SIM_MOUSE="900,800,1,0;900,800,0,0;900,800,1,0" dressed mouse_outside $F4 --ticks 8 --expect-not "text: God mode" &
kept='[Settings]\nMouse control=0\n' SIM_MOUSE="$home" dressed mouse_switched_off $F4 --ticks 8 --expect-not "text: God mode" --expect-not "called blockGameInput" &
wait
cat "$out"/*.res; echo "$(grep -hc '^ok' "$out"/*.res | paste -sd+ | bc 2>/dev/null || grep -l '^ok' "$out"/*.res | wc -l) of $(ls "$out"/*.res | wc -l) passed"
! grep -q FAIL "$out"/*.res
