# Cross-platform C++ demonstration
DN5MD0015 | Weeks 1–3 | Teaching example, not a Project Apex solution

This small console program reads one line from a text file and prints its contents and the operating-system label selected at compilation. The same source is compiled separately for each target. A Windows executable is not a Linux executable; this demonstrates **source portability**, not binary portability.

## Quick start: local Windows development

Use your existing supported C++ setup where possible. For a new Windows setup, use Visual Studio Build Tools with the Desktop development with C++ workload (MSVC and a Windows SDK), CMake and Git. VS Code is an editor, not a compiler; its Microsoft C/C++ and CMake Tools extensions are optional conveniences. On a managed computer, contact college IT or your tutor before installing anything. Do not install WSL, Linux or a virtual machine for this activity.

1. Extract this ZIP to a folder you own. Open the folder containing `CMakeLists.txt` in VS Code.
2. Open a Developer PowerShell for Visual Studio (or the configured terminal for your existing compiler). Check `cmake --version`, `git --version` and `cl` for MSVC (or `g++ --version` for an existing GCC setup). The project declares CMake 3.16 as its minimum, but the commands below require CMake/CTest 3.26+ (including --no-tests=error) and a C++17-capable compiler.
3. From the project root, run these commands:

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --verbose --no-tests=error
```

CTest runs the executable for you. No need to find the executable manually. With a typical Visual Studio generator, a direct run is `& .\build\Release\portable_demo.exe .\data\message.txt`; other generators may place it in `build` instead. The successful result should include `Platform: Windows` and `Message: Hello from a shared C++ codebase!`.

If CMake selected the wrong compiler, use a new build directory or your tutor's approved toolchain; do not reuse a CMake cache configured for a different compiler. Existing MinGW setups can use an appropriate installed generator (for example, `-G "MinGW Makefiles"` when available), with GCC and its build tool on PATH.

## Hosted Windows and Linux using GitHub Actions

The supplied workflow `.github/workflows/cross-platform.yml` configures, builds and executes six tests on two GitHub-hosted environments: `windows-2025` and `ubuntu-24.04`. The test suite checks real process outputs and exit codes, not simply successful compilation. No local Linux installation is needed. Runner labels are fixed for repeatability, but image contents can be updated by GitHub; record the actual OS/compiler reported in the logs.

1. Sign in to GitHub with an account approved for your coursework. Confirm that private repositories, GitHub Actions and hosted runner usage are permitted and that your allowance is sufficient. Do not include confidential employer code, data, credentials or secrets.
2. Create a new **private, empty** repository in GitHub (do not initialise with a README, .gitignore or licence). Use a name such as `portable-cpp-demo`. If your institution requires another platform, agree an equivalent route with the tutor.
3. In the extracted project root, run the following commands (replace `YOUR-ACCOUNT` with your actual GitHub username/organisation and use the repository URL GitHub displays). Git may ask you to set your author identity and authenticate using the approved browser/credential flow.

```powershell
git init -b main
git add .
git commit -m "Add cross-platform teaching example"
git remote add origin https://github.com/YOUR-ACCOUNT/portable-cpp-demo.git
git push -u origin main
```

The `git add .` command includes the hidden `.github` folder and its workflow. Check it is visible in the repository after pushing. Do not upload the generated `build` folder. If Git is unavailable locally, use a tutor-supported repository upload route and ensure the workflow file retains its exact path.

4. Open the repository's **Actions** tab and select the workflow run triggered by the push. If necessary, enable Actions in accordance with institutional policy. You can also select the workflow and use **Run workflow** on the main branch.
5. Open each matrix job. Examine the Configure, Build and Run actual executable through CTest steps. The expected Linux label is `Platform: Linux`; the expected Windows label is `Platform: Windows`. Both should report six passing tests, including expected failure handling. If a run fails, examine the failed step before assuming the code is broken.
6. For teaching, retain the commit hash, job OS, compiler identification, test results and relevant excerpts. Redact account names or identifiers if sharing logs. A green build on one OS is not evidence of execution on a second OS.

A private repository's hosted-runner usage may count against an included allowance or incur charges depending on account settings; check the organisation's limits and billing policy before enabling paid usage. Do not enable paid usage just for this session. The tutor can provide an approved alternative if access is unavailable.

## Files and test expectations

| File | Purpose |
|---|---|
| `src/main.cpp` | Small shared C++ console program |
| `CMakeLists.txt` | Compiler settings, build target and CTest registration |
| `tests/check.cmake` | Runs executable; checks exit code, output and error stream |
| `data/` | Text-file fixtures, including path with spaces, CRLF and empty input |
| `.github/workflows/cross-platform.yml` | Two-platform CI build and execution workflow |

| Test | Expected exit code | Expected result |
|---|---:|---|
| normal | 0 | Platform label and message |
| spaces | 0 | Same message from a path containing spaces |
| crlf | 0 | Same message from CRLF input |
| missing | 1 | Cannot open input file |
| empty | 1 | No input line |
| usage | 2 | Usage message when no argument is supplied |

## Troubleshooting

- `cmake` not recognised: check installation and PATH; reopen your configured terminal.
- No C++ compiler found: check the MSVC workload, SDK and Developer PowerShell, or use your existing approved toolchain.
- Actions workflow not listed: check `.github/workflows/cross-platform.yml` is committed to `main` and Actions is permitted.
- A build passes but tests fail: inspect the actual stdout, stderr and exit code in the CTest output. Do not remove or weaken a test to obtain a green run.
- No hosted runner access: contact your tutor for an alternative authorised environment. Linux GCC and Linux Clang are two toolchains, not two distinct operating systems.

## Official references

- VS Code C++: https://code.visualstudio.com/docs/cpp/config-msvc
- CMake download: https://cmake.org/download/
- Git: https://git-scm.com/downloads
- GitHub Actions matrix jobs: https://docs.github.com/en/actions/how-tos/write-workflows/choose-what-workflows-do/run-job-variations
- Hosted runner reference: https://docs.github.com/en/actions/reference/runners/github-hosted-runners
- Checkout action: https://github.com/actions/checkout

This example demonstrates concepts only. Develop your own telemetry solution for Assignment 2 and follow the permitted AI-use and submission requirements of the approved assessment brief.
