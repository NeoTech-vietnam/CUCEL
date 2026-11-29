# CUCEL

Independent NeoCam module copied from NeoLab firmware.

Implementation, public contracts, module.cmake and owned tests live here.
Product configuration is supplied by neocam_csw/Conf. See the integration
README for host tests, live overrides and publication instructions.

## Compiler mappings

`Platform/Platform_Types.h` selects native C integer declarations using the
compiler's target macros and validates their ranges. The supported C profiles
are:

| Compiler target | `sint32` / `uint32` | `sint64` / `uint64` |
| --- | --- | --- |
| GCC Xtensa, including ESP32-S3 | signed / unsigned `long` | signed / unsigned `long long` |
| GCC MinGW x86-64 Windows | signed / unsigned `int` | signed / unsigned `long long` |
| GCC x86-64 Linux with LP64 | signed / unsigned `int` | signed / unsigned `long` |

The 8-bit and 16-bit types remain native `char` and `short` declarations.
`<stdint.h>` supplies integer-limit constants used by consumers; the AUTOSAR
typedefs themselves use the native declarations above. `<limits.h>` supplies
the native range checks. Unsupported compiler families or target ABIs produce
a compile error rather than selecting a guessed mapping. Clang and MSVC are
not supported by this initial boundary.

Host mappings support native logic tests for the existing ESP32 project profile.
CPU/endian settings, boolean, floating-point and `_least` types are unchanged.
This change does not add C++ support.

From this module repository, run the compile checks with Python 3.12 or newer
and a supported compiler:

```text
python test/run_platform_tests.py
```

The runner uses `CC`, defaulting to `cc`. In an activated ESP-IDF 6.0.1 terminal,
select `xtensa-esp32s3-elf-gcc` as `CC` to check the target mapping. The checks
compile without producing or executing firmware. They cover integer widths,
signedness, limit availability, standard printf formats and unsupported-profile
rejection.

## Reference-project CI

Pushes to any branch, including main/master, run the reference projects selected
in `ci_targets.yml`. Tag pushes are excluded. The current target is
`NeoTech-vietnam/neocam_csw` on `feat/cucel`, using this module's exact pushed
commit as the `CUCEL` package. An Ubuntu compiler check runs before dispatch.
The module check follows the integration build and reports its result.

Set repository Actions secret `INTEGRATION_DISPATCH_TOKEN` with Actions: Read and
write and Contents: Read-only on **neocam_csw**. The integration project's
main/default branch remains forbidden as a target, regardless of the module's
source branch.

## Documentation

Read the [published CUCEL specification](https://neotech-vietnam.github.io/CUCEL/specification.html)
or build the [reStructuredText documentation](docs/index.rst) from this repository.
