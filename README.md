# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## Secure Encrypted Ethernet Communication using FRDM-A-S32K344
This project implements a configurable secure encrypted Ethernet communication node that can operate in three different modes—Transmit (TX), Receive (RX) and Intruder —selected at build time using compile‑time macros. Depending on which macro is enabled during compilation, the firmware conditionally includes only the logic required for that mode.
```c
/* Macro for NODE selection: Select TX_BOARD, RX_BOARD or INTRUDER_BOARD and
 * flash its corresponding profile */
#define TX_BOARD            (1u) /* TX_BOARD is selected */
#define RX_BOARD            (0u)
#define INTRUDER_BOARD      (0u)
```

TX Node Mode (TX_BOARD) - In this mode, the device encrypts an image and transmits Ethernet frames when the transmission button is pressed. If the encrypt button is pressed, the Ethernet frames will contain the encrypted image. If the encrypt button is not pressed, the Ethernet frames will contain the base image.

RX Node Mode (RX_BOARD) -
The device listens for incoming Ethernet frames and processes the data to display the received image in the LCD display. When the encrypt button is pressed the decryption is enabled.

Intruder Node Mode (INTRUDER_BOARD) - The device listens for incoming Ethernet frames and processes the data to display the received image in the LCD display. Intruder does not have access to decryption.

This project has the option to define if the on-board push buttons are used or external user push buttons connected to PTE24 and PTE25.
```c
/* Macro for BUTTON selection: Select INTERNAL_BUTTONS or EXTERNAL_BUTTONS and
 * flash its corresponding profile.*/
#define INTERNAL_BUTTONS    (1u) // SW2   = Encryption, SW3   = Transmission
#define EXTERNAL_BUTTONS    (0u) // PTE24 = Encryption, PTE25 = Transmission
```

#### Boards: FRDM-A-S32K344
#### Categories: Communication
#### Peripherals: Siul2, Crypto 43 HSE, ETH 43 GMAC
#### Toolchains: S32 Design Studio IDE

## Table of Contents
1. [Software and Tools](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Results](#step4)
5. [Support](#step6)
6. [Release Notes](#step7)

## 1. Software and Tools<a name="step1"></a>
### 1.1 FRDM Automotive Bundle for S32K3
This example was developed using the FRDM Automotive Bundle for S32K3 + S32M27. To download and install the complete software and tools ecosystem, use the following link:
- [ FRDM Automotive S32K3 + S32M27 Board Installation Package](https://www.nxp.com/app-autopackagemgr/automotive-software-package-manager:AUTO-SW-PACKAGE-MANAGER?currentTab=0&selectedDevices=S32K3&applicationVersionID=203)

### 1.2 Security Real-Time Drivers Crypto 7.0.1 P02
As the application uses cryptography and the Hardware Security Engine (HSE) peripheral, it is necessary to download the Security Real-time drivers Crypto 7.0.1 P02 and the S32K344 HSE Standard Firmware to the bundle by following the next steps:

1. Click on the Software Library tab. [<p align="center"><img src="images/bundleSoftwareLibrary.png" width="500"/></p>](./images/bundleSoftwareLibrary.png)
2. Select S32K3 checkbox in the Devices tab to filter the results. [<p align="center"><img src="images/bundleDevices.png" width="200"/></p>](./images/bundleDevices.png)
3. Type **Security Real-Time Drivers Crypto** in the search bar and click in the checkbox to select it. Confirm that the vesion is **7.0.1 P02**. [<p align="center"><img src="images/bundleCryptoDrivers.png" width="500"/></p>](./images/bundleCryptoDrivers.png)
4. Type **S32K344 HSE Standard Firmware** in the search bar and click in the checkbox to select it. Confirm that the version is **RTM 0.2.55.0**. [<p align="center"><img src="images/bundleHSE.png" width="500"/></p>](./images/bundleHSE.png)
5. Click on Generate Bundle Installer button and confirm that the package contains all the drivers as shown. [<p align="center"><img src="images/bundle.png" width="500"/></p>](./images/bundle.png)

## 2. Hardware<a name="step2"></a>
### 2.1 Required Hardware
- Personal Computer
- Type-C USB cable
- Switch Gigabit Ethernet GS108
- 3 * Ethernet cable
- 3 * [2.8" TFT touch shield for Arduino](https://www.adafruit.com/product/1651)
- 3 * [FRDM-A-S32K344](https://www.nxp.com/design/design-center/development-boards-and-designs/S32K344MINI-EVB)[<p align="center"><img src="https://www.nxp.com/assets/images/en/dev-board-image/S32K344-EVB-TOP.png" width="400"/></p>](https://www.nxp.com/assets/images/en/dev-board-image/S32K344-EVB-TOP.png)


### 2.3 Debugger Connection
- Connect the PEmicro debugger to the Cortex Debug connector
- Connect debugger USB to PC
- Power the FRDM-A-S32K344 using the USB-C cable or connect USB C cable directly to the board for power supply and debug capabi​lities

## 3. Setup<a name="step3"></a>

### 3.1 Import the Project into S32 Design Studio IDE
1. Open S32 Design Studio IDE, in the Dashboard Panel, choose **Import project from Application Code Hub**.
[<p align="center"><img src="images/import_project_1.png" width="400"/></p>](./images/import_project_1.png)

2. You can find the demo you need by searching for the name directly. Open the project, click the **GitHub link** from this window, S32 Design Studio IDE will automatically retrieve project attributes then click **Next>**.
[<p align="center"><img src="images/import_project_3.png" width="600"/></p>](./images/import_project_3.png)

3. Select **main** branch and then click **Next>**.
[<p align="center"><img src="images/import_project_4.png" width="600"/></p>](./images/import_project_4.png)

4. Select your local path for the repo in **Destination->Directory:** window. The S32 Design Studio IDE will clone the repo into this path, click **Next>**.
[<p align="center"><img src="images/import_project_5.png" width="600"/></p>](./images/import_project_5.png)

5. Select **Import existing Eclipse projects** then click **Next>**.
[<p align="center"><img src="images/import_project_6.png" width="600"/></p>](./images/import_project_6.png)

6. Select the project in this repo (only one project in this repo) then click **Finish**.
[<p align="center"><img src="images/import_project_7.png" width="600"/></p>](./images/import_project_7.png)

7. After loading the project, there is a message **NXP GCC 10.2 compiler not found**: Right-click on the project and select **Quick Fix** to install the required compiler:
[<p align="center"><img src="images/S32DS_Qfix.png" width="600"/></p>](./images/S32DS_Qfix.png)
Alternatively, navigate to **S32DS Extensions and Updates** > **NXP GCC 10.2** > **Install and add the NXP GCC 10.2 compiler**:
[<p align="center"><img src="images/S32DS_GCC.png" width="600"/></p>](./images/S32DS_GCC.png)

### 3.2 Connect the Hardware
Before connecting the display to the board it is necessary to solder 3 SMD pads to enable SPI transmission. The pads correspond to SI, SO and SCK marked in the silkscreen as 11, 12 and 13 respectivelly (yellow circle in the image). To connect the display to the board, follow the next image to make sure the pins in the board marked by red coincide with the pins in the display marked by red. [<p align="center"><img src="images/hardware.png" width="500"/></p>](./images/hardware.png)

### 3.3 Generating, Building and Running the Example
1. Import the HSE using FRDM-A-S32K344 project from Application Code Hub following the steps above. In Project Explorer, right-click the project and select **Update Code and Build Project** and then go to **Debug**. The project must be executed twice in order to enable the HSE in the board.

> Note: This is a mandatory step to compile the Secure Encrypted Ethernet Communication project.
2. In Project Explorer, right-click the project and select **Update Code and Build Project**. This will generate the configuration (Pins, Clocks, Peripherals), update the source code and build the project using the active configuration (e.g. Debug_FLASH). Make sure the build completes successfully and the *.elf file is generated without errors.
[<p align="center"><img src="images/UpdateCodeAndBuildProject.png" width="500"/></p>](./images/UpdateCodeAndBuildProject.png)
Press **Yes** in the **SDK Component Management** pop-up window to continue. If a error appears related to the NXP GCC 10.2 not installed, right click on it and select Quick Fix.

> Note: Save .elf file in a safe location (clean project will remove Debug_FLASH folder) as it will be needed for flashing the other boards with the alternative node mode (RX_BOARD, TX_BOARD or INTRUDER_BOARD).

3. To generate the other executables, the macros must be modified to use the other node mode. In the app_cfg.h file within the src folder. Change the macro definition from `#define TX_BOARD (1u)` to `#define TX_BOARD (0u)` and `#define RX_BOARD (0u)` to `#define RX_BOARD (1u)`. To set the intruder, repeat previous steps but set `TX_BOARD` and `RX_BOARD` to `(0u)` and `INTRUDER_BOARD` to `(1u)` in the macro definition  for the intruder board. 

4. Then clean project and build again to generate the RX node executable.

5. Go to **Debug** and select **Debug Configurations**. Select **GDB PEMicro Interface Debugging**:
[<p align="center"><img src="images/DebugConfigurations.png" width="500"/></p>](./images/DebugConfigurations.png)

Use the controls to control the program flow.

> Note: The GDB PEMicro Interface Debugging configuration uses default ports 6224 and 7224. In example are provided 2 debug configurations, one with default ports and another one with custom ports to support debugging of 2 boards simultaneously on the same PC. You must change the `C/C++ Application` path in the debug configuration to point to the generated *.elf file, one for TX node and one for RX node. In one launch configuration, select one board (for example USB1) and in the second launch configuration, select the other board (for example USB2).

## 4. Results<a name="step4"></a>
When one board is connected as transmitter, one as receiver and other as intruder, using three ETH cables to the Switch, the image on the transmitter board will appear in the display, on the receiver and intruder board, the image will appear when the transmit button is pressed in the transmitter. If the encrypt button is pressed in both transmitter and receiver, the image will show complete but encrypted in the intruder.
[<p align="center"><img src="images/result.gif" width="500"/></p>](./images/result.gif)

## 5. Support<a name="step6"></a>
For general technical questions related to NXP microcontrollers, please use the *[NXP Community Forum](https://community.nxp.com/)*.
#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;A&ndash;S32K344-blue)]()

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-ETH_43_GMAC-yellow)]()
[![Peripheral badge](https://img.shields.io/badge/Peripheral-Crypto_43_HSE-yellow)]()
[![Peripheral badge](https://img.shields.io/badge/Peripheral-Siul2-yellow)]()

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-S32%20Design%20Studio%20IDE-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=s32_design_studio_ide)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)

## 6. Release Notes<a name="step7"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        |March 04<sup>th</sup> 2026|
| 1.1     | Updated to FRDM Automotive S32K3 + S32M27 (RTD 7.0.1)        |August 24<sup>th</sup> 2026|