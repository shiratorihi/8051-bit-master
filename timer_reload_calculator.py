# By Shiratori @ GUET
# 2026-12-01, last modified 2026-12-08

print("-----8051 timer based freq gen reload value calculator-----")
clock_freq_mhz = float(input("Clock freq of your MCU (MHz): "))
clock_freq = clock_freq_mhz * 1000000
clock_cycle = int(input("Clock steps of your MCU (6/12): "))
while True:
    print("==============================================")
    try:
        target_freq = float(input("Target overflow freq (Hz): "))
    except Exception:
        print("Invalid input, exiting...")
        break
    timer_tick_freq = clock_freq / clock_cycle
    division_factor_8 = timer_tick_freq / target_freq
    division_factor_16 = (timer_tick_freq / target_freq) - 9
    reload_value_8 = round(256 - division_factor_8)
    reload_value_16 = round(65536 - division_factor_16)
    reload_value_8 = max(min(reload_value_8, 255), 0)
    reload_value_16 = max(min(reload_value_16, 65535), 0)
    actual_freq_8 = timer_tick_freq / (256 - reload_value_8)
    actual_freq_16 = timer_tick_freq / (65545 - reload_value_16)
    error_hz_8 = actual_freq_8 - target_freq
    error_hz_16 = actual_freq_16 - target_freq
    error_margin_8 = error_hz_8 / target_freq
    error_margin_16 = error_hz_16 / target_freq

    print("----------------------------------------------")
    print(f"8-bit timer @ {clock_freq_mhz:g}MHz, {clock_cycle}T mode\n")
    if abs(error_margin_8) > 0.5:
        print("Unreachable freq")
    else:
        print(f"Closest freq reachable: {actual_freq_8:.2f}Hz")
        print(f"Error margin: {error_margin_8:.2%}")
        print(f"Reload value: {reload_value_8} or THn = 0x{reload_value_8:02X};")
    print("----------------------------------------------")
    print(f"16-bit timer @ {clock_freq_mhz:g}MHz, {clock_cycle}T mode\n")
    if abs(error_margin_16) > 0.5:
        print("Unreachable freq")
    else:
        print(f"Closest freq reachable: {actual_freq_16:.2f}Hz")
        print(f"Error margin: {error_margin_16:.2%}")
        print(f"Reload value: {reload_value_16} or THn = 0x{reload_value_16 // 256:02X}; TLn = 0x{reload_value_16 % 256:02X};")
