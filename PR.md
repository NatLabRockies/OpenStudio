## epmodel: wrap the EnergyPlus space load `:Instance` / `:Definition` objects

EnergyPlus gained `Xxx:Instance` + `Xxx:Definition` pairs for space loads, a port of `OS:Xxx` / `OS:Xxx:Definition`. This wraps them in epmodel, mirroring the `model::` API.

### Structure

- New bases, following `model/`: `SpaceLoad` (parent zone/space), `SpaceLoadInstance` (definition, multiplier, `makeUnique()`), `SpaceLoadDefinition` (`instances()`, cascading `remove()`).
- The legacy combined objects (`ElectricEquipment`, `Lights`, `People`, ...) stay as they are, so IDFs using them still load. They moved to `SpaceLoad/` and are now `SpaceLoad`s, as are the `SpaceInfiltration*` objects.
- New pairs: `ElectricEquipment`, `GasEquipment`, `HotWaterEquipment`, `SteamEquipment`, `OtherEquipment`, `Lights`, `People`, `ElectricEquipmentITEAirCooled`. Each is a `XxxInstance` + `XxxDefinition`.

### Differences vs `model::`

- **No default schedule sets:**
  - required schedules default to the always-on schedule;
  - `reset*Schedule()` re-assigns the default instead of blanking a required field;
  - loading attaches the defaults to blank fields.
- **People:** E+ requires an Activity Level Schedule. New instances get a shared 120 W/person `ScheduleConstant` (**TODO**: replace once there is a DefaultScheduleSet).
- **ITE:**
  - Design Fan Air Flow Rate per Power Input is set to 0.0001 m3/s-W, matching openstudio-standards and the E+ examples.
  - The design power input methods use E+'s keys (`EquipmentLevel`, `Watts/Area`); model's `Watts/Unit` is still accepted.
  - `supplyAirNode()` is added; it isn't auto-filled.
- **Lights:** the return air, radiant and visible fraction setters reject a sum > 1, since E+ treats it as a severe error.
- **Not exposed yet (TODO):** the Lights return/exhaust air nodes and the ITE room air model nodes.
- **SpaceType:** epmodel's `SpaceType` is an E+ `SpaceList`, so `setSpaceType()` points the parent field at it. It fails where E+ only accepts a zone or space (ITE, infiltration ELA / flow coefficient).
- **Out of scope:** life-cycle cost and EMS methods.

Each commit description lists its own caveats.
