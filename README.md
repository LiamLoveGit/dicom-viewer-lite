# DicomViewerLite

DicomViewerLite is a lightweight, high-performance medical image viewer developed in C++. It is designed to handle large DICOM series (5000+ slices) with minimal latency and smooth user interaction.

## 🚀 Key Features (Roadmap)
- **Fast Scanning**: Rapid indexing of thousands of DICOM files without blocking the UI.
- **High Performance**: Smooth scrolling/stacking through 5000+ slices.
- **Asynchronous Architecture**: Decoupled UI and decoding threads using a custom Thread Pool.
- **Smart Caching**: Implements LRU (Least Recently Used) cache to manage memory footprint.
- **Prefetching Logic**: Predictive background loading of adjacent slices to eliminate perceived lag.

## 🛠 Tech Stack
- **Language**: C++20
- **Framework**: MFC (Microsoft Foundation Classes)
- **DICOM Toolkit**: [DCMTK](https://dcmtk.org/)
- **Build System**: Visual Studio 2022 / vcpkg (Manifest Mode)
- **Rendering**: GDI / GDI+ (Planned transition to OpenGL for GPU acceleration)

## 📦 Getting Started
1. Install [vcpkg](https://github.com/microsoft/vcpkg).
2. Clone this repository.
3. Open `build/vs2022/DicomViewerLite.sln` in Visual Studio 2022.
4. Build the solution (vcpkg will automatically install DCMTK via manifest mode).

## 📄 License
MIT License