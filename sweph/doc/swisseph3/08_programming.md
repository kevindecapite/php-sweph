# Programming Environment

The Swiss Ephemeris is a library written in portable C. The same code can be used for creation of Windows DLLs and link libraries. All data files are fully portable between different hardware architectures.

## Source code and data files

The source code, the documentation and the compressed ephemeris files are maintained in the public GitHub repositories <https://github.com/aloistr/swisseph3> (Swiss Ephemeris 3) and <https://github.com/aloistr/swisseph> (Swiss Ephemeris 2). The readme file in the repository describes what can be downloaded and from where.

The library contains a built-in ephemeris for the years 1200 CE to 2400 CE (the files sepl_12.se3 and sepl_18.se3). For the whole time range of DE441, install the 51 ephemeris files sepl\*.se3, which cover 600 years each (see chapter 2).

## Programming interface and test programs

All functions of the library are described in the programmer's documentation "Swiss Ephemeris 3 - Programming interface" (swephprg).

The test program swetest computes positions and many other results from the command line; its source code [swetest.c]{.file} and the small sample programs [swemini.c]{.file} and [swectx.c]{.file} (contexts) are part of the source code. A Linux (x86-64) version of swetest can be downloaded from <https://github.com/aloistr/swisseph3/tree/main/bin>, a Windows version (swetest.exe, with swedll64.dll) from <https://github.com/aloistr/swisseph3/tree/main/windows>, and an online version is found at <https://www.astro.com/swisseph/swetest.htm>.

## State, threads and contexts

Between two calls, the library keeps data that later calls use: the settings (e.g. the ephemeris path, the geographic position of the observer, the sidereal mode), the open ephemeris files, and some results of earlier calls. Together these data are called the state of the library. Every thread of a program has its own state, so several threads can compute at the same time, each with its own settings.

Since release 3.01.00 a program can also create further states, called contexts, e.g. one for each observer or sidereal mode, and pass them to the context functions swe_ctx_X(). Programs that do not use contexts need no change. See chapter 20 "Contexts" of the programmer's documentation; the sample program [swectx.c]{.file} shows their use.

## Windows

The folder windows of the repository, <https://github.com/aloistr/swisseph3/tree/main/windows>, contains the DLLs swedll32.dll and swedll64.dll with their import libraries, the programs swetest.exe and swevents.exe (64 bit), the sample program swewin32.exe (32 bit) with its source code, and declarations of the DLL functions for Visual Basic and VBA. The DLLs have the same names and export the same functions as the DLLs of release 2.10.04 and, since 3.01.00, the context functions. Like those, they are built with clang-cl, the clang compiler with the command-line options of Microsoft's compiler, and lld-link, the LLVM linker for Windows programs.

## Mailing list

For more information, please check the archive of the Swiss Ephemeris mailing list, by topic or by message:

<https://groups.io/g/swisseph/topics>

<https://groups.io/g/swisseph/messages>
