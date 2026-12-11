import json

with open("pci.ids", "r", encoding="utf-8", errors="replace") as f:
    lines = f.read().splitlines()

devices = []     # (vendor_id, device_id, vendor_name, device_name)
subsystems = []  # (vendor_id, device_id, subvendor_id, subdevice_id, subsys_name)

vendor_id = 0
vendor_name = ""
device_id = 0

for line in lines:
    if not line.strip() or line.startswith("#"):
        continue

    # Stop when reaching the PCI Class code section at the bottom ("C 00 ...")
    if line.startswith("C "):
        break

    if not line.startswith("\t"):
        parts = line.split("  ", 1)
        vendor_id = int(parts[0], 16)
        vendor_name = parts[1].strip()

    elif line.startswith("\t") and not line.startswith("\t\t"):
        parts = line.strip().split("  ", 1)
        device_id = int(parts[0], 16)
        device_name = parts[1].strip()
        devices.append((vendor_id, device_id, vendor_name, device_name))

    elif line.startswith("\t\t"):
        # Format: "\t\tXXXX YYYY  Subsystem Name" (single space between IDs, two before name)
        ids_part, subsys_name = line.strip().split("  ", 1)
        sub_v, sub_d = ids_part.split(" ", 1)
        subsystems.append((
            vendor_id, device_id,
            int(sub_v, 16), int(sub_d, 16),
            subsys_name.strip()
        ))

# Guarantee strict ascending order for C binary search
devices.sort(key=lambda x: (x[0], x[1]))
subsystems.sort(key=lambda x: (x[0], x[1], x[2], x[3]))

# json.dumps() safely escapes quotes (") and backslashes (\) for C string literals
with open("pci_ids_generated.h", "w", encoding="utf-8") as out:
    out.write("#pragma once\n#include <stdint.h>\n\n")
    
    out.write("static const pci_device_entry_t pci_devices[] = {\n")
    for v, d, v_name, d_name in devices:
        out.write(f"    {{ 0x{v:04X}, 0x{d:04X}, {json.dumps(v_name)}, {json.dumps(d_name)} }},\n")
    out.write("};\n\n")

    out.write("static const pci_subsys_entry_t pci_subsystems[] = {\n")
    for v, d, sv, sd, s_name in subsystems:
        out.write(f"    {{ 0x{v:04X}, 0x{d:04X}, 0x{sv:04X}, 0x{sd:04X}, {json.dumps(s_name)} }},\n")
    out.write("};\n")

print(f"Generated {len(devices)} devices and {len(subsystems)} subsystems.")
