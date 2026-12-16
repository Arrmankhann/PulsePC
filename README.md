# PulsePC — Windows PC Health & Diagnostic System

**Version 3.0 | Windows 10 / 11 (64-bit) | Native desktop application**

PulsePC is a portable Windows utility designed to help users and IT support technicians monitor system performance, inspect hardware and identify common PC issues. It brings system information, diagnostics, storage health, driver inventory and controlled Windows service management together in a single desktop interface.

This personal portfolio project demonstrates an AI-assisted approach to software development, Windows troubleshooting, system administration and technical documentation.

## Preview

![PulsePC desktop application design preview](Design_Preview.png)

*Illustrative design preview with simulated readings.*

## Features

| Module | Functionality |
| --- | --- |
| Overview | Live CPU and RAM usage, performance history, disk capacity, uptime and network throughput. |
| Hardware | Processor, memory, graphics adapter, operating system and hardware details. |
| Diagnostics | Rule-based system checks, warnings and troubleshooting recommendations. |
| Processes | Search and sort running processes by CPU or memory usage. |
| Sensors | NVIDIA GPU temperature, utilization and VRAM usage; CPU package temperature when a compatible sensor provider is available. |
| Drive Health | Physical drive health, reported SMART failure predictions, temperature, wear, power-on time and read/write errors where supported. |
| Drivers | Search installed Windows Plug and Play drivers, classes and versions. |
| Services | Inspect running and stopped Windows services; safely start or stop selected optional services. |
| Reports | Export system diagnostics and recommendations as a PDF or text file. |

## Download and run

1. Download the Windows ZIP package from the repository's **Releases** section.
2. Extract the ZIP into a folder on your PC.
3. Open `PulsePC.exe`.
4. Allow the first background inventory scan to complete. Use **Refresh** if necessary.
5. Navigate through the sidebar to inspect hardware, run diagnostics or export a report.

### System requirements

- Windows 10 or Windows 11, 64-bit (x64).
- No installer, browser, Python runtime or internet connection required.
- Windows PowerShell is used in the background for hardware and driver inventory.
- Some service-control operations may require administrator permissions.

## Service management and safety

PulsePC uses a limited allowlist of optional services, including Print Spooler, Windows Search, SysMain and certain Xbox services.

- Start and stop actions require explicit confirmation.
- Critical system and security services are read-only.
- Stops are blocked if active service dependencies exist or cannot be verified.
- Startup types are never modified.
- No services are automatically stopped or disabled.
- System data is processed locally; the application does not upload diagnostic reports or telemetry.

## Technologies used

- **C** — native application logic
- **Win32 API and GDI** — Windows desktop interface and system monitoring
- **Windows Service Control Manager** — service enumeration and controlled start/stop operations
- **Windows PowerShell and WMI/CIM** — hardware, storage and driver inventory
- **NVIDIA NVML** — GPU utilization, temperature and dedicated graphics memory
- **PDF generation** — local diagnostic report export
- **GCC, GNU binutils and Python** — build tooling and executable verification

## Project structure

```text
PulsePC/
├── README.md
├── README.txt
├── Design_Preview.png
├── PulsePC.exe
├── SHA256.txt
└── source/
    ├── pulsepc.c
    ├── advanced.inc
    ├── advanced_ui.inc
    ├── report.inc
    ├── imports.inc
    ├── build.py
    ├── verify.py
    └── test_desktop.c
```

## Build from source

The provided build scripts target a Linux x64 environment with GCC, GNU binutils and Python 3. Run the following commands from the repository root:

```bash
cd source
python3 build.py
python3 verify.py
```

The build generates the portable Windows executable. For developers, the source directory also includes `test_desktop.c`, which exercises the application using mocked Windows APIs.

## Testing and limitations

- The executable was structurally verified as a native Windows x64 GUI application.
- Automated smoke tests exercised all eight pages, PDF export and service-management safeguards using simulated Windows APIs.
- The application has launched successfully on the project owner's Windows PC. Comprehensive testing across hardware configurations remains ongoing.
- Live GPU monitoring currently supports NVIDIA through NVML.
- CPU package temperature requires a compatible running LibreHardwareMonitor or OpenHardwareMonitor WMI provider.
- SMART and drive reliability counters depend on the device, controller and Windows provider. Unavailable readings are not treated as healthy readings.
- Troubleshooting advice is rule-based and is not a substitute for a full hardware diagnosis.
- The executable is unsigned; Windows may display an unknown-publisher warning. Do not bypass security software.

## About the project

PulsePC was created as a practical portfolio project for IT Support, Desktop Support and Technical Support roles. It reflects interests in PC hardware, Windows system administration, diagnostics and AI-assisted development.

**Project owner:** Armaan Khan  
**Education:** B.Com (Computer Applications), 2026  
**Development approach:** AI-assisted development, hands-on testing and technical documentation.

## Future improvements

- Broader GPU sensor support
- Expanded temperature monitoring
- Additional hardware and network diagnostic tools
- More extensive compatibility testing and signed releases
