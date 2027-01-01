#!/usr/bin/env bash
# Runs the trainer in ViceHook's plugin simulator (SDK/sim in its release zip), without the game.
# usage: tests/simulator.sh <path to vhsim.exe>
cd "$(dirname "$0")/.." || exit 2
sim="$1"; plugin="dist/NeonTrainer.asi"; out="$(mktemp -d)"
F4="--key F4"; UP="--key 0x68"; DOWN="--key 0x62"; LEFT="--key 0x64"; RIGHT="--key 0x66"; OK="--key 0x65"; BACK="--key 0x60"
run() {
    local name="$1"; shift
    if timeout 50 "$sim" "$plugin" --quiet --result PLAYER_PED_ID=7 --result GET_ENTITY_MAX_HEALTH=200 --result DOES_ENTITY_EXIST=1 \
        --result GET_MAX_WANTED_LEVEL=6 "$@" >"$out/$name.log" 2>&1 </dev/null; then echo "ok   $name" >"$out/$name.res"
    else { echo "FAIL $name"; tail -15 "$out/$name.log" | cut -c1-200; } >"$out/$name.res"; fi
}
player="$F4 $OK"; stars="$player $DOWN $DOWN $DOWN"; three="$RIGHT $RIGHT $RIGHT"; vehicle="$F4 $DOWN $DOWN $OK"; teleport="$F4 $DOWN $DOWN $DOWN $OK"; world="$F4 $UP $OK"

run load --expect "toast: Neon Trainer loaded" &
run open $F4 --expect "text: Neon Trainer" --expect "text: Health, police, money and movement" &
run closed --expect-not "text: Neon Trainer" &
run closes $F4 $BACK --ticks 1 --expect "text: Neon Trainer" &
run scroll $player $UP --ticks 2 --expect "text: Invisible" --expect "text: 10 / 10" &
run god_on $player $OK --ticks 2 --expect "SET_ENTITY_INVINCIBLE(7, 0, 1" &
run god_off $player $OK $OK --expect "SET_ENTITY_INVINCIBLE(7, 0, 0" &
run heal $player $DOWN $OK --ticks 2 --expect "SET_ENTITY_HEALTH(7, 0, 200," --expect "toast: Healed" &
run never_wanted $player $DOWN $DOWN $OK --ticks 2 --expect "SET_MAX_WANTED_LEVEL(0)" &
run stars_6 $stars $three $three $OK --result GET_PLAYER_WANTED_LEVEL=6 --ticks 200 --expect "VI_RAISE_PLAYER_WANTED_LEVEL(7, 0, 6)" --expect "toast: Wanted level: 6" &
run stars_3 $stars $three $OK --result GET_PLAYER_WANTED_LEVEL=3 --ticks 200 --expect "SET_MAX_WANTED_LEVEL(3)" --expect "SET_MAX_WANTED_LEVEL(6)" --expect "toast: Wanted level: 3" &
run stars_down $stars $three $LEFT $OK --result GET_PLAYER_WANTED_LEVEL=2 --ticks 200 --expect "toast: Wanted level: 2" &
wait
run stars_mismatch $stars $three $three $OK --result GET_PLAYER_WANTED_LEVEL=5 --ticks 200 --expect "Asked for 6 stars, the game gave 5" &
run stars_refused $stars $three $OK --ticks 200 --expect "No stars" --expect "SET_MAX_WANTED_LEVEL(6)" &
run stars_clear $stars $OK --ticks 5 --expect "Wanted level cleared" --expect-not "VI_RAISE" &
run cash $stars $DOWN $OK --ticks 60 --expect "called moneyAdd" --expect "toast: Wallet +" &
run weapons $F4 $DOWN $OK $OK --ticks 3 --expect "called giveWeapon" --expect "weapons given" &
run spawn $vehicle $OK $DOWN $OK $OK --ticks 3 --expect "called spawnVehicle" &
run repair_none $vehicle $DOWN $OK --ticks 2 --expect "Not in a vehicle" &
run repair $vehicle $DOWN $OK --result GET_VEHICLE_PED_IS_USING=9 --ticks 2 --expect "SET_VEHICLE_FIXED(9, 0)" &
run no_waypoint $teleport $OK --ticks 2 --expect "Set a waypoint" &
run place $teleport $DOWN $DOWN $OK $OK --result HAS_COLLISION_LOADED_AROUND_ENTITY=1 --ticks 90 --expect "FREEZE_ENTITY_POSITION(7, 0, 0)" --expect "Teleported: " &
run weather $world $OK $DOWN $OK --ticks 2 --expect "SET_WEATHER_TYPE" --expect "toast: Weather: Sunny" &
wait
cat "$out"/*.res; echo "$(grep -hc '^ok' "$out"/*.res | paste -sd+ | bc 2>/dev/null || grep -l '^ok' "$out"/*.res | wc -l) of $(ls "$out"/*.res | wc -l) passed"
! grep -q FAIL "$out"/*.res
