### Adobe InDesign SDK Setup

- Download the latest InDesign SDK from the Adobe Developer portal.
- Install/Extract to:
	- Windows: `C:\Adobe\InDesign SDK`
	- macOS: `/Applications/Adobe InDesign SDK`
- Set environment variable `INDESIGN_SDK_PATH` if using a custom location.
- Ensure required toolchains:
	- Windows: Visual Studio 2019+ with C++ Desktop workload
	- macOS: Xcode 12+
- Update `CMakeLists.txt` paths if needed.

Notes:
- Actual linking requires the correct InDesign SDK libraries for your InDesign version.
- This project uses simulated SDK calls in code; replace with real API calls when integrating.
