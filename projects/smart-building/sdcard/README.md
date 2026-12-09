# SD card seed data

`users.csv` is the demo user table loaded by the hub at boot. The format is:

```
uid,name,role,enabled
01020304,Alice,admin,1
```

The other files (`access_log.csv`, `room_log.csv`, `system.log`) are created
and appended at runtime. They are ignored by git on purpose, so a normal run
does not leave the repository dirty. Wokwi writes the card contents back to
this folder when the simulation stops (`wokwi.toml`).
