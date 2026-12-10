# Hardware test checklist

For each supported board/core version:
- [ ] Compile BasicConnection.
- [ ] Confirm setup SSID is visible from a phone.
- [ ] Join setup AP and load `http://192.168.4.1`.
- [ ] Scan and compare visible 2.4 GHz networks with another device.
- [ ] Select a WPA2 network and save credentials.
- [ ] Confirm station connection and IP.
- [ ] Reboot and confirm saved credentials reconnect.
- [ ] Test wrong password and connection timeout.
- [ ] Test portal remains available when configured.
- [ ] Test `resetSettings()` and credential clearing.

Record exact board, module, Arduino core version, test date, and serial logs. Mark a platform supported only after tests pass.
