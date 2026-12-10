/*
    File           cpuidbe.cpp
    Brief          CPUID Backend DLL implementation for Windows
    Copyright      2026 Shawn M. Crawford [sleepy]
    Date           05/29/2026
    Author         Shawn M. Crawford [sleepy]
*/
#include <bitset>
#include <stdlib.h>
#include <iomanip>
#include <iostream>
#include <string>
#include <windows.h>
#include <cstring>
#include <sstream>
#include <intrin.h>
#include "pch.h"
#include "cpuidbe.h"
#include <string.h>
#include <vector>
//#include <ios>

using namespace std;

/*
 * Extracts a range of bits from a 32-bit integer.
 * @param number The integer from which to extract bits, cannot exceed 31.
 * @param startPosition The starting position of the bit range (0-based index).
 * @param length The number of bits to extract.
 * @return The extracted bits as an integer.
 */
int ExtractBits(int number, int startPosition, int length) {
    unsigned int shifted = (number >> startPosition);
	unsigned int mask = (1u << length) - 1;
    return shifted & mask;
}

// Pad a number with zeros to make it 8 characters long, return the padded hex string
/*
string ZeroPadNumber(int num, int zeros) {
    std::stringstream ss;
    // Convert integer to string
    ss << std::hex << num;
    std::string paddedString;
    // Get the string from stringstream
    ss >> paddedString;

    int stringLength = paddedString.length();
    for (int i = 0; i < zeros - stringLength; i++)
    {
        paddedString = "0" + paddedString;
    }
    return paddedString;
}
*/

void IntToBinary32(int num, char* str, bool nullTerminate = true) {
    // Loop through all 32 bits, starting from the Most Significant Bit (MSB)
    for (int i = 31; i >= 0; i--) {
        // Shift the bit to the 1st position and check if it is 1 or 0
        str[31 - i] = ((num >> i) & 1) ? '1' : '0';
    }
    // Append the null terminator to make it a valid C string
    if (nullTerminate) {
        str[32] = '\0';
    }
}

char* Concat(const char* a, const char* b) {
    int lena = strlen(a);
    int lenb = strlen(b);
    char* con = (char*)malloc(lena + lenb + 1);
    // copy & concat (including string termination)
    memcpy(con, a, lena);
    memcpy(con + lena, b, lenb + 1);
    return con;
}

#pragma region Custom

/**
 * Gets the binary representation of a specific CPUID register value.
 * @param leaf The CPUID leaf value (e.g. 0x0, 0x1, 0x2...0x8000000A...).
 * @param subleaf The CPUID subleaf value (e.g. 0x0, 0x1, 0x2...).
 * @param registerIndex The index of the register to retrieve, EAX = 0x0, EBX = 0x1, ECX = 0x2, EDX = 0x3.
 * @return A pointer to the binary string representing the register value in binary format.
 */
extern "C" __declspec(dllexport) char* __cdecl GetCustom(unsigned int leaf, unsigned int subleaf, unsigned int registerIndex)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, leaf, subleaf);
    char binaryStr[33];
    IntToBinary32(cpuInfo[registerIndex], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }

    return result;
}

/**
 * Gets the binary representation of a specific CPUID register value.
 * @param leaf The CPUID leaf value (e.g. 0x0, 0x1, 0x2...0x8000000A...).
 * @param subleaf The CPUID subleaf value (e.g. 0x0, 0x1, 0x2...).
 * @param registerIndex The index of the register to retrieve, EAX = 0x0, EBX = 0x1, ECX = 0x2, EDX = 0x3.
 * @param k The number of bits to extract starting from the position 'pos'.
 * @return A pointer to the binary string representing the register value in binary format.
 */
extern "C" __declspec(dllexport) int __cdecl GetCustomRangeFromStartBit(unsigned int leaf, unsigned int subleaf, unsigned int registerIndex, unsigned int k)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, leaf, subleaf);

    unsigned int result = ExtractBits(cpuInfo[registerIndex], 0, k);

    return result;
}

/**
 * Gets the boolean representation of a specific CPUID register bit value.
 * @param leaf The CPUID leaf value (e.g. 0x0, 0x1, 0x2...0x8000000A...).
 * @param subleaf The CPUID subleaf value (e.g. 0x0, 0x1, 0x2...).
 * @param registerIndex The index of the register to retrieve, EAX = 0x0, EBX = 0x1, ECX = 0x2, EDX = 0x3.
 * @param pos The starting position of the bit to extract (0-based index).
 * @return A pointer to the bit representing the register value as a boolean.
 */
extern "C" __declspec(dllexport) bool __cdecl GetCustomBitAsBool(unsigned int leaf, unsigned int subleaf, unsigned int registerIndex, unsigned int pos)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, leaf, subleaf);

    unsigned int result = ExtractBits(cpuInfo[registerIndex], pos, 1);

    return (bool)result;
}

#pragma endregion

#pragma region EAX=0x00000000: Highest Function Parameter and Manufacturer ID

extern "C" __declspec(dllexport) char* __cdecl GetEAX0EAX()
{
    return GetCustom(0x00000000, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0EBX()
{
    return GetCustom(0x00000000, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0ECX()
{
    return GetCustom(0x00000000, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0EDX()
{
    return GetCustom(0x00000000, 0, 3);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0EAXHightestFunctionParameter()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0EBXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0);

    char vendor[5];
    memcpy(vendor, &cpuInfo[1], 4); // EBX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0ECXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0);

    char vendor[5];
    memcpy(vendor, &cpuInfo[2], 4); // ECX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0EDXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0);

    char vendor[5];
    memcpy(vendor, &cpuInfo[3], 4); // EDX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0EBXEDXECXCpuVendor()
{
    int cpuInfo[4] = {0};

    // Call CPUID with EAX = 0 to get vendor string information
    __cpuid(cpuInfo, 0);

    // The vendor string is stored across EBX, EDX, and ECX in that order
    // EBX (4 bytes) + EDX (4 bytes) + ECX (4 bytes) = 12 bytes
    char vendor[13];
    memcpy(vendor, &cpuInfo[1], 4); // EBX
    memcpy(vendor + 4, &cpuInfo[3], 4); // EDX
    memcpy(vendor + 8, &cpuInfo[2], 4); // ECX
    vendor[12] = '\0'; // Null-terminate the string

    char* result = (char*)malloc(13);
    if (result) {
        strcpy_s(result, 13, vendor);
    }

    return result;
}

#pragma endregion

#pragma region EAX=0x00000001: Processor Info and Feature Bits

extern "C" __declspec(dllexport) char* __cdecl GetEAX1EAX()
{
    return GetCustom(0x00000001, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX1EBX()
{
    return GetCustom(0x00000001, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX1ECX()
{
    return GetCustom(0x00000001, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX1EDX()
{
    return GetCustom(0x00000001, 0, 3);
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EAX0_3_SteppingId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int steppingId = ExtractBits(cpuInfo[0], 0, 4);

    return steppingId;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EAX4_7_ModelId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int modelId = ExtractBits(cpuInfo[0], 4, 4);

    return modelId;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EAX8_11_FamilyId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int familyId = ExtractBits(cpuInfo[0], 8, 4);

    return familyId;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EAX12_13_ProcessorType()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int processorType = ExtractBits(cpuInfo[0], 12, 2);

    return processorType;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EAX14_15_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int reserved14_15 = ExtractBits(cpuInfo[0], 14, 2);

    return reserved14_15;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EAX16_19_ExtendedModelId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int extendedModelId = ExtractBits(cpuInfo[0], 16, 4);

    return extendedModelId;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EAX16_19_ExtendedModelIdLeftShifted()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int extendedModelId = ExtractBits(cpuInfo[0], 16, 4);
    unsigned int familyId = ExtractBits(cpuInfo[0], 8, 4);
    //unsigned int extendedModelIdLeftShifted = 0;
    //if (familyId == 0x6 || familyId == 0xF)
    //{
        unsigned int extendedModelIdLeftShifted = extendedModelId << 4;
    //}

    return extendedModelIdLeftShifted;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EAX_CalculatedProcessorModel()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int extendedModelId = ExtractBits(cpuInfo[0], 16, 4);
    unsigned int extendedModelIdLeftShifted = extendedModelId << 4;
    unsigned int modelId = ExtractBits(cpuInfo[0], 4, 4);
    //if (familyId == 0x6 || familyId == 0xF)
    //{
        unsigned int processorModel = modelId + extendedModelIdLeftShifted;
    //}
    return processorModel;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EAX20_27_ExtendedFamilyId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int extendedFamilyId = ExtractBits(cpuInfo[0], 20, 8);

    return extendedFamilyId;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EAX28_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int reserved28_31 = ExtractBits(cpuInfo[0], 28, 4);

    return reserved28_31;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EBX0_7_BrandIndex()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int brandIndex = ExtractBits(cpuInfo[1], 0, 8);

    return brandIndex;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EBX8_15_CLFLUSHLineSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int clflushLineSize = ExtractBits(cpuInfo[1], 8, 8);

    return clflushLineSize;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EBX16_23_MaxNumAddrIdsLogProcsInPhyPckg()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int maxNumAddrIdsLogProcsInPhyPckg = ExtractBits(cpuInfo[1], 16, 8);

    return maxNumAddrIdsLogProcsInPhyPckg;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EBX24_31_LocalAPICID()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int localAPICID = ExtractBits(cpuInfo[1], 24, 8);

    return localAPICID;
}

// ECX feature bits
/* SSE3 (Prescott New Instructions - PNI) - (SSE3). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX0_SSE3IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int sse3Supported = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)sse3Supported;
}

/* PCLMULQDQ (carry-less multiply) instruction - (PCLMULQDQ). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX1_PCLMULQDQIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int pclmulqdqSupported = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)pclmulqdqSupported;
}

/* 64-bit debug store (edx bit 21) - (DTES64). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX2_DTES64IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int dtes64Supported = ExtractBits(cpuInfo[2], 2, 1);

    return (bool)dtes64Supported;
}

/* MONITOR and MWAIT instructions (PNI) - (MONITOR). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX3_MONITORIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int monitorSupported = ExtractBits(cpuInfo[2], 3, 1);

    return (bool)monitorSupported;
}

/* CPL qualified debug store - (DS-CPL). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX4_DSCPLIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int dscplSupported = ExtractBits(cpuInfo[2], 4, 1);

    return (bool)dscplSupported;
}

/* Virtual Machine eXtensions - (VMX). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX5_VMXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int vmxSupported = ExtractBits(cpuInfo[2], 5, 1);

    return (bool)vmxSupported;
}

/* Safer Mode Extensions (LaGrande) (GETSEC instruction) - (SMX). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX6_SMXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int smxSupported = ExtractBits(cpuInfo[2], 6, 1);

    return (bool)smxSupported;
}

/* Enhanced SpeedStep Technology - (EST). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX7_ESTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int estSupported = ExtractBits(cpuInfo[2], 7, 1);

    return (bool)estSupported;
}

/* Thermal Monitor 2 - (TM2).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX8_TM2IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int tm2Supported = ExtractBits(cpuInfo[2], 8, 1);

    return (bool)tm2Supported;
}

/* Supplemental SSE3 instructions - (SSSE3). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX9_SSSE3IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int ssse3Supported = ExtractBits(cpuInfo[2], 9, 1);

    return (bool)ssse3Supported;
}

/* L1 Context ID - (CNXT-ID). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX10_CNXTIDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int cnxtidSupported = ExtractBits(cpuInfo[2], 10, 1);

    return (bool)cnxtidSupported;
}

/* Silicon Debug interface - (SDBG). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX11_SDBGIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int sdbgSupported = ExtractBits(cpuInfo[2], 11, 1);

    return (bool)sdbgSupported;
}

/* Fused multiply-add (FMA3) - (FMA). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX12_FMAIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int fmaSupported = ExtractBits(cpuInfo[2], 12, 1);

    return (bool)fmaSupported;
}

/* CMPXCHG16B instruction - (CMPXCHG16B).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX13_CMPXCHG16BIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int cmpxchg16bSupported = ExtractBits(cpuInfo[2], 13, 1);

    return (bool)cmpxchg16bSupported;
}

/* Can disable sending task priority messages - (xTPR Update Control). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX14_xTPRUpdateControlIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int xtpRUpdateControlSupported = ExtractBits(cpuInfo[2], 14, 1);

    return (bool)xtpRUpdateControlSupported;
}

/* Perfmon & debug capability - (PDCM). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX15_PDCMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int pdcmsupported = ExtractBits(cpuInfo[2], 15, 1);

    return (bool)pdcmsupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 16, 1);

    return (bool)reservedSupported;
}

/* Process context identifiers (CR4 bit 17) - (PCID). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX17_PCIDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int pcidSupported = ExtractBits(cpuInfo[2], 17, 1);

    return (bool)pcidSupported;
}

/* Direct cache access for DMA writes - (DCA). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX18_DCAIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int dcaSupported = ExtractBits(cpuInfo[2], 18, 1);

    return (bool)dcaSupported;
}

/* SSE4.1 instructions - (SSE4.1). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX19_SSE41IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int sse41Supported = ExtractBits(cpuInfo[2], 19, 1);

    return (bool)sse41Supported;
}

/* SSE4.2 instructions - (SSE4.2). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX20_SSE42IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int sse42Supported = ExtractBits(cpuInfo[2], 20, 1);

    return (bool)sse42Supported;
}

/* x2APIC (enhanced APIC) - (X2APIC). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX21_X2APICIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int x2apicSupported = ExtractBits(cpuInfo[2], 21, 1);

    return (bool)x2apicSupported;
}

/* MOVBE instruction (big-endian) - (MOVBE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX22_MOVBEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int movbeSupported = ExtractBits(cpuInfo[2], 22, 1);

    return (bool)movbeSupported;
}

/* POPCNT instruction - (POPCNT).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX23_POPCNTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int popcntSupported = ExtractBits(cpuInfo[2], 23, 1);

    return (bool)popcntSupported;
}

/* APIC implements one-shot operation using a TSC deadline value - (TSC-Deadline). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX24_TSCDeadlineIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int tscDeadlineSupported = ExtractBits(cpuInfo[2], 24, 1);

    return (bool)tscDeadlineSupported;
}

/* AES instruction set - (AES-NI). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX25_AESNIIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int aesniSupported = ExtractBits(cpuInfo[2], 25, 1);

    return (bool)aesniSupported;
}

/* Extensible processor state save/restore: XSAVE, XRSTOR, XSETBV, XGETBV instructions - (XSAVE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX26_XSAVEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int xsaveSupported = ExtractBits(cpuInfo[2], 26, 1);

    return (bool)xsaveSupported;
}

/* XSAVE enabled by OS - (OSXSAVE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX27_OSXSAVEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int osxsaveSupported = ExtractBits(cpuInfo[2], 27, 1);

    return (bool)osxsaveSupported;
}

/* Advanced Vector Extensions (256-bit SIMD) - (AVX). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX28_AVXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int avxSupported = ExtractBits(cpuInfo[2], 28, 1);

    return (bool)avxSupported;
}

/* Floating-point conversion instructions to/from FP16 format - (F16C). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX29_F16CIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int f16cSupported = ExtractBits(cpuInfo[2], 29, 1);

    return (bool)f16cSupported;
}

/* RDRAND (on-chip random number generator) feature - (RDRAND). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX30_RDRANDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int rdrandSupported = ExtractBits(cpuInfo[2], 30, 1);

    return (bool)rdrandSupported;
}

/* Hypervisor present (always zero on physical CPUs) - (Hypervisor). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1ECX31_HypervisorIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int hypervisorSupported = ExtractBits(cpuInfo[2], 31, 1);

    return (bool)hypervisorSupported;
}

// EDX feature bits
/* Onboard x87 FPU - (FPU). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX0_FPUIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int fpuSupported = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)fpuSupported;
}

/* Virtual 8086 mode extensions (such as VIF, VIP, PVI) - (VME). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX1_VMEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int vmeSupported = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)vmeSupported;
}

/* Debugging extensions (CR4 bit 3) - (DE).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX2_DEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int deSupported = ExtractBits(cpuInfo[3], 2, 1);

    return (bool)deSupported;
}

/* Page Size Extension (4 MB pages) - (PSE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX3_PSEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int pseSupported = ExtractBits(cpuInfo[3], 3, 1);

    return (bool)pseSupported;
}

/* Time Stamp Counter and RDTSC instruction - (TSC). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX4_TSCIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int tscSupported = ExtractBits(cpuInfo[3], 4, 1);

    return (bool)tscSupported;
}

/* Model-specific registers and RDMSR/WRMSR instructions  - (MSR). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX5_MSRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int msrSupported = ExtractBits(cpuInfo[3], 5, 1);

    return (bool)msrSupported;
}

/* Physical Address Extension - (PAE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX6_PAEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int paeSupported = ExtractBits(cpuInfo[3], 6, 1);

    return (bool)paeSupported;
}

/* Machine Check Exception - (MCE).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX7_MCEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int mceSupported = ExtractBits(cpuInfo[3], 7, 1);

    return (bool)mceSupported;
}

/* CMPXCHG8B (compare-and-swap) instruction - (CX8). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX8_CX8IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int cx8Supported = ExtractBits(cpuInfo[3], 8, 1);

    return (bool)cx8Supported;
}

/* Onboard Advanced Programmable Interrupt Controller - (APIC). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX9_APICIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int apicSupported = ExtractBits(cpuInfo[3], 9, 1);

    return (bool)apicSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX10_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 10, 1);

    return (bool)reservedSupported;
}

/* SYSENTER and SYSEXIT fast system call instructions  - (SEP). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX11_SEPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int sepSupported = ExtractBits(cpuInfo[3], 11, 1);

    return (bool)sepSupported;
}

/* Memory Type Range Registers - (MTRR).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX12_MTRRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int mtrrSupported = ExtractBits(cpuInfo[3], 12, 1);

    return (bool)mtrrSupported;
}

/* Page Global Enable bit in CR4 - (PGE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX13_PGEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int pgeSupported = ExtractBits(cpuInfo[3], 13, 1);

    return (bool)pgeSupported;
}

/* Machine Check Architecture - (MCA).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX14_MCAIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int mcaSupported = ExtractBits(cpuInfo[3], 14, 1);

    return (bool)mcaSupported;
}

/* Conditional move: CMOV, FCMOV and FCOMI instructions - (CMOV). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX15_CMOVIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int cmovSupported = ExtractBits(cpuInfo[3], 15, 1);

    return (bool)cmovSupported;
}

/* Page Attribute Table - (PAT).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX16_PATIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int patSupported = ExtractBits(cpuInfo[3], 16, 1);

    return (bool)patSupported;
}

/* 36-bit Page Size Extension - (PSE-36). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX17_PSE36IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int pse36Supported = ExtractBits(cpuInfo[3], 17, 1);

    return (bool)pse36Supported;
}

/* Processor Serial Number supported and enable - (PSN). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX18_PSNIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int psnSupported = ExtractBits(cpuInfo[3], 18, 1);

    return (bool)psnSupported;
}

/* CLFLUSH cache line flush instruction (SSE2)  - (CLFSH). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX19_CLFSHIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int clflushSupported = ExtractBits(cpuInfo[3], 19, 1);

    return (bool)clflushSupported;
}

/* No-execute (NX) bit (Itanium only, reserved on other CPUs - (NX). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX20_NXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int nxSupported = ExtractBits(cpuInfo[3], 20, 1);

    return (bool)nxSupported;
}

/* Debug store: save trace of executed jumps - (DS). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX21_DSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int dsSupported = ExtractBits(cpuInfo[3], 21, 1);

    return (bool)dsSupported;
}

/* Onboard thermal control MSRs for ACPI - (ACPI). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX22_ACPIIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int acpiSupported = ExtractBits(cpuInfo[3], 22, 1);

    return (bool)acpiSupported;
}

/* MMX instructions (64-bit SIMD) - (MMX). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX23_MMXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int mmxSupported = ExtractBits(cpuInfo[3], 23, 1);

    return (bool)mmxSupported;
}

/* FXSAVE, FXRSTOR instructions, CR4 bit 9 - (FXSR). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX24_FXSRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int fxsrSupported = ExtractBits(cpuInfo[3], 24, 1);

    return (bool)fxsrSupported;
}

/* Streaming SIMD Extensions (SSE) / Katmai New Instructions 128-bit SIMD - (SSE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX25_SSEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int sseSupported = ExtractBits(cpuInfo[3], 25, 1);

    return (bool)sseSupported;
}

/* SSE2 instructions - (SSE2). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX26_SSE2IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int sse2Supported = ExtractBits(cpuInfo[3], 26, 1);

    return (bool)sse2Supported;
}

/* CPU cache implements self-snoop - (SS). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX27_SSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int ssSupported = ExtractBits(cpuInfo[3], 27, 1);

    return (bool)ssSupported;
}

/* Max APIC IDs reserved field is Valid - (HTT). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX28_HTTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int httSupported = ExtractBits(cpuInfo[3], 28, 1);

    return (bool)httSupported;
}

/* Thermal monitor automatically limits temperature - (TM). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX29_TMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int tmSupported = ExtractBits(cpuInfo[3], 29, 1);

    return (bool)tmSupported;
}

/* IA64 processor emulating x86 - (IA64). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX30_IA64IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int ia64Supported = ExtractBits(cpuInfo[3], 30, 1);

    return (bool)ia64Supported;
}

/* Pending Break Enable (PBE# pin) wakeup capability - (PBE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX1EDX31_PBEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1, 0);

    unsigned int pbeSupported = ExtractBits(cpuInfo[3], 31, 1);

    return (bool)pbeSupported;
}

#pragma endregion

#pragma region EAX=0x00000002: Cache and TLB Descriptor Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX2EAX()
{
    return GetCustom(0x00000002, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX2EBX()
{
    return GetCustom(0x00000002, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX2ECX()
{
    return GetCustom(0x00000002, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX2EDX()
{
    return GetCustom(0x00000002, 0, 3);
}

/* If the cache and TLB descriptors are invalid (EAX). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EAX31_IsInvalidCacheAndTblDescriptorsEAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int isInvalidCacheAndTblDescriptors = ExtractBits(cpuInfo[0], 31, 1);

    return (bool)isInvalidCacheAndTblDescriptors;
}

/* Number of times to query CPUID with 0x2 (should be 1). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EAX0_7_NumberOfTimeToQueryCPUIDWithEAX2()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int timesToQuery = ExtractBits(cpuInfo[0], 0, 8);

    return timesToQuery;
}

/* Cache and TLB Descriptor Information (EAX byte 1). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EAX8_15_CacheAndTLBDescriptorInformation1()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int cacheAndTLBDescriptorInformation = ExtractBits(cpuInfo[0], 8, 8);

    return cacheAndTLBDescriptorInformation;
}

/* Cache and TLB Descriptor Information (EAX byte 2). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EAX16_23_CacheAndTLBDescriptorInformation2()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int cacheAndTLBDescriptorInformation = ExtractBits(cpuInfo[0], 16, 8);

    return cacheAndTLBDescriptorInformation;
}

/* Cache and TLB Descriptor Information (EAX byte 3). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EAX24_31_CacheAndTLBDescriptorInformation3()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int cacheAndTLBDescriptorInformation = ExtractBits(cpuInfo[0], 24, 8);

    return cacheAndTLBDescriptorInformation;
}

/* If the cache and TLB descriptors are invalid (EBX). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EBX31_IsInvalidCacheAndTblDescriptorsEBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int isInvalidCacheAndTblDescriptors = ExtractBits(cpuInfo[1], 31, 1);

    return (bool)isInvalidCacheAndTblDescriptors;
}

/* Cache and TLB Descriptor Information (EBX byte 1). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EBX8_15_CacheAndTLBDescriptorInformation1()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int cacheAndTLBDescriptorInformation = ExtractBits(cpuInfo[1], 8, 8);

    return cacheAndTLBDescriptorInformation;
}

/* Cache and TLB Descriptor Information (EBX byte 2). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EBX16_23_CacheAndTLBDescriptorInformation2()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int cacheAndTLBDescriptorInformation = ExtractBits(cpuInfo[1], 16, 8);

    return cacheAndTLBDescriptorInformation;
}

/* Cache and TLB Descriptor Information (EBX byte 3). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EBX24_31_CacheAndTLBDescriptorInformation3()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int cacheAndTLBDescriptorInformation = ExtractBits(cpuInfo[1], 24, 8);

    return cacheAndTLBDescriptorInformation;
}

/* If the cache and TLB descriptors are invalid (ECX). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_ECX31_IsInvalidCacheAndTblDescriptorsECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int isInvalidCacheAndTblDescriptors = ExtractBits(cpuInfo[2], 31, 1);

    return (bool)isInvalidCacheAndTblDescriptors;
}

/* Cache and TLB Descriptor Information (ECX byte 1). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_ECX8_15_CacheAndTLBDescriptorInformation1()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int cacheAndTLBDescriptorInformation = ExtractBits(cpuInfo[2], 8, 8);

    return cacheAndTLBDescriptorInformation;
}

/* Cache and TLB Descriptor Information (ECX byte 2). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_ECX16_23_CacheAndTLBDescriptorInformation2()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int cacheAndTLBDescriptorInformation = ExtractBits(cpuInfo[2], 16, 8);

    return cacheAndTLBDescriptorInformation;
}

/* Cache and TLB Descriptor Information (ECX byte 3). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_ECX24_31_CacheAndTLBDescriptorInformation3()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int cacheAndTLBDescriptorInformation = ExtractBits(cpuInfo[2], 24, 8);

    return cacheAndTLBDescriptorInformation;
}

/* If the cache and TLB descriptors are invalid (EDX). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EDX31_IsInvalidCacheAndTblDescriptorsEDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int isInvalidCacheAndTblDescriptors = ExtractBits(cpuInfo[3], 31, 1);

    return (bool)isInvalidCacheAndTblDescriptors;
}

/* Cache and TLB Descriptor Information (EDX byte 1). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EDX8_15_CacheAndTLBDescriptorInformation1()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int cacheAndTLBDescriptorInformation = ExtractBits(cpuInfo[3], 8, 8);

    return cacheAndTLBDescriptorInformation;
}

/* Cache and TLB Descriptor Information (EDX byte 2). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EDX16_23_CacheAndTLBDescriptorInformation2()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int cacheAndTLBDescriptorInformation = ExtractBits(cpuInfo[3], 16, 8);

    return cacheAndTLBDescriptorInformation;
}

/* Cache and TLB Descriptor Information (EDX byte 3). */
extern "C" __declspec(dllexport) int __cdecl GetEAX2_EDX24_31_CacheAndTLBDescriptorInformation3()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x2, 0);

    unsigned int cacheAndTLBDescriptorInformation = ExtractBits(cpuInfo[3], 24, 8);

    return cacheAndTLBDescriptorInformation;
}

#pragma endregion

#pragma region EAX=0x00000003: Processor Serial Number

extern "C" __declspec(dllexport) char* __cdecl GetEAX3EAX()
{
    return GetCustom(0x00000003, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX3EBX()
{
    return GetCustom(0x00000003, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX3ECX()
{
    return GetCustom(0x00000003, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX3EDX()
{
    return GetCustom(0x00000003, 0, 3);
}

/* Pentium 3 CPUs - 96-bit Serial Number. */
extern "C" __declspec(dllexport) char* __cdecl GetEAX3_EAX_EDX_ECX_Pentium3CPU96BitSerialNumber()
{
    int cpuInfo[4] = { 0 };
    __cpuidex(cpuInfo, 0x3, 0);

    char eaxBinaryStr[33];
    IntToBinary32(cpuInfo[0], eaxBinaryStr);

    char edxBinaryStr[33];
    IntToBinary32(cpuInfo[3], edxBinaryStr);
    
    char ecxBinaryStr[33];
    IntToBinary32(cpuInfo[2], ecxBinaryStr);
	
    char* con = Concat(eaxBinaryStr, edxBinaryStr);
    con = Concat(con, ecxBinaryStr);

    char* result = (char*)malloc(strlen(con) + 1);
    if (result) {
        strcpy_s(result, strlen(con) + 1, con);
    }

    return result;
}

/* Transmeta Crusoe and Efficeon CPUs - 128-bit Serial Number. */
extern "C" __declspec(dllexport) char* __cdecl GetEAX3_EAX_EDX_ECX_TransmetaCrusoeAndEfficeonCPU128BitSerialNumber()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x3, 0);

    char eaxBinaryStr[33];
    IntToBinary32(cpuInfo[0], eaxBinaryStr);

    char ebxBinaryStr[33];
    IntToBinary32(cpuInfo[1], ebxBinaryStr);

    char ecxBinaryStr[33];
    IntToBinary32(cpuInfo[2], ecxBinaryStr);

    char edxBinaryStr[33];
    IntToBinary32(cpuInfo[3], edxBinaryStr);

    char* con = Concat(eaxBinaryStr, ebxBinaryStr);
    con = Concat(con, ecxBinaryStr);
    con = Concat(con, edxBinaryStr);

    char* result = (char*)malloc(strlen(con) + 1);
    if (result) {
        strcpy_s(result, strlen(con) + 1, con);
    }

    return result;
}

#pragma endregion

#pragma region EAX=0x00000004: Cache Level Descriptors

/**
extern "C" __declspec(dllexport) char* __cdecl GetEAX4EAX()
{
    return GetCustom(0x00000004, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4EBX()
{
    return GetCustom(0x00000004, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4ECX()
{
    return GetCustom(0x00000004, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4EDX()
{
    return GetCustom(0x00000004, 0, 3);
}
**/

#pragma endregion

#pragma region EAX=0x00000004: Cache Hierarchy and Topology

extern "C" __declspec(dllexport) char* __cdecl GetEAX4EAX(int ecxSubLeaf)
{
    return GetCustom(0x00000004, ecxSubLeaf, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4EBX(int ecxSubLeaf)
{
    return GetCustom(0x00000004, ecxSubLeaf, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4ECX(int ecxSubLeaf)
{
    return GetCustom(0x00000004, ecxSubLeaf, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4EDX(int ecxSubLeaf)
{
    return GetCustom(0x00000004, ecxSubLeaf, 3);
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EAX0_4_CacheType(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int cacheType = ExtractBits(cpuInfo[0], 0, 5);

    return cacheType;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EAX5_7_CacheLevel(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int cacheLevel = ExtractBits(cpuInfo[0], 5, 3);

    return cacheLevel;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EAX8_SelfInitCacheLevel(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int selfInitCacheLevel = ExtractBits(cpuInfo[0], 8, 1);

    return selfInitCacheLevel;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EAX9_FullyAssociativeCache(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int fullyAssociativeCache = ExtractBits(cpuInfo[0], 9, 1);

    return fullyAssociativeCache;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EAX10_WBINVDCacheInvalidationExecutionScope(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int wbinvdCacheInvalidationExecutionScope = ExtractBits(cpuInfo[0], 10, 1);

    return wbinvdCacheInvalidationExecutionScope;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EAX11_CacheInclusiveness(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int cacheInclusiveness = ExtractBits(cpuInfo[0], 11, 1);

    return cacheInclusiveness;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EAX12_13_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[0], 12, 2);

    return reservedBits;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EAX14_25_MaxNumAddrIDsForLogicalProcsSharingThisCacheMinusOne(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int max = ExtractBits(cpuInfo[0], 14, 12);

    return max;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EAX26_31_MaxNumAddrIDsForProcCoresInPhysicalPackageMinusOne(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int max = ExtractBits(cpuInfo[0], 26, 6);

    return max;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EBX0_11_SystemCoherencyLineSizeInBytesMinusOne(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int lineSize = ExtractBits(cpuInfo[1], 0, 12);

    return lineSize;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EBX12_21_PhysicalLinePartitionsMinusOne(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int physicalLinePartitions = ExtractBits(cpuInfo[1], 12, 10);

    return physicalLinePartitions;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EBX22_31_WaysOfCacheAssociativityMinusOne(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int waysOfCacheAssociativity = ExtractBits(cpuInfo[1], 22, 10);

    return waysOfCacheAssociativity;
}

extern "C" __declspec(dllexport) unsigned int __cdecl GetEAX4ECX0_31_NumberOfSetsInCacheMinusOne(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    return cpuInfo[2];
}

// For any caches that are valid and not fully-associative, the value returned in ECX 
// is the number of sets in the cache minus 1. (For fully-associative caches, ECX 
// should be treated as if it return the value 0.) For any given cache described by a 
// sub-leaf of CPUID leaf 4 or 8000'001Dh, the total cache size in bytes can be 
// computed as:
// CacheSize = (EBX[11:0] + 1) * (EBX[21:12] + 1) * (EBX[31:22] + 1) * (ECX + 1)
extern "C" __declspec(dllexport) int __cdecl GetEAX4TotalCacheSizeInBytes(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int ebx11_0 = ExtractBits(cpuInfo[1], 0, 12);
    unsigned int ebx21_12 = ExtractBits(cpuInfo[1], 12, 10);
    unsigned int ebx31_22 = ExtractBits(cpuInfo[1], 22, 10);
    unsigned int ecx = cpuInfo[2];

    unsigned int cacheSize = (ebx11_0 + 1) * (ebx21_12 + 1) * (ebx31_22 + 1) * (ecx + 1);

    return cacheSize;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX0_WBINVDCacheInvalidationExecutionScope(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int wbinvdCacheInvalidationExecutionScope = ExtractBits(cpuInfo[3], 0, 1);

    return wbinvdCacheInvalidationExecutionScope;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX1_CacheInclusiveness(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int cacheInclusiveness = ExtractBits(cpuInfo[3], 1, 1);

    return cacheInclusiveness;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX2_ComplexCacheIndexing(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int complexCacheIndexing = ExtractBits(cpuInfo[3], 2, 1);

    return complexCacheIndexing;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX3_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[3], 3, 1);

    return reservedBits;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX4_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[3], 4, 1);

    return reservedBits;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX5_7_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[3], 5, 3);

    return reservedBits;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX8_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[3], 8, 1);

    return reservedBits;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX9_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[3], 9, 1);

    return reservedBits;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX10_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[3], 10, 1);

    return reservedBits;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX11_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[3], 11, 1);

    return reservedBits;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX12_13_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[3], 12, 2);

    return reservedBits;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX14_21_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[3], 14, 8);

    return reservedBits;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX22_25_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[3], 22, 4);

    return reservedBits;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX4EDX26_31_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[3], 26, 6);

    return reservedBits;
}

#pragma endregion

#pragma region EAX=0x00000005: MONITOR/MWAIT Features

extern "C" __declspec(dllexport) char* __cdecl GetEAX5EAX()
{
    return GetCustom(0x00000005, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX5EBX()
{
    return GetCustom(0x00000005, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX5ECX()
{
    return GetCustom(0x00000005, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX5EDX()
{
    return GetCustom(0x00000005, 0, 3);
}

/* Smallest monitor-line size in bytes. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_EAX0_15_SmallestMonitorLineSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int smallestMonitorLineSize = ExtractBits(cpuInfo[0], 0, 16);

    return smallestMonitorLineSize;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_EAX16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 16, 16);

    return reserved;
}

/* Largest monitor-line size in bytes. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_EBX0_15_LargestMonitorLineSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int largestMonitorLineSize = ExtractBits(cpuInfo[1], 0, 16);

    return largestMonitorLineSize;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_EBX16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 16, 16);

    return reserved;
}

/* Enumeration of MONITOR/MWAIT extensions in ECX and EDX supported (EMX). */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_ECX0_EnumOfMonitorMWAITExtensionsInECXAndEDXSupported_EMX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int emx = ExtractBits(cpuInfo[2], 0, 1);

    return emx;
}

/* Supports treating interrupts as break-events for MWAIT even when interrupts are disabled (IBE). */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_ECX1_SupportsTreatingInterruptsAsBreakEventsForMWAITEvenWhenInterruptsAreDisabled_IBE()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int ibe = ExtractBits(cpuInfo[2], 1, 1);

    return ibe;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_ECX2_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 2, 1);

    return reserved;
}

/* Allow MWAIT to be used for power management without setting up memory monitoring with MONITOR (Monitorless_­MWAIT). */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_ECX3_AllowMWAITToBeUsedForPowerManagementWithoutSettingUpMemoryMonitoringWithMONITOR_Monitorless_MWAIT()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int monitorlessMWAIT = ExtractBits(cpuInfo[2], 3, 1);

    return monitorlessMWAIT;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_ECX4_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 4, 28);

    return reserved;
}

/* Number of C0 sub-states supported for MWAIT. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_EDX0_3_NumberOfC0SubStatesSupportedForMWAIT()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int numberOfC0SubStates = ExtractBits(cpuInfo[3], 0, 4);

    return numberOfC0SubStates;
}

/* Number of C1 sub-states supported for MWAIT. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_EDX4_7_NumberOfC1SubStatesSupportedForMWAIT()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int numberOfC1SubStates = ExtractBits(cpuInfo[3], 4, 4);

    return numberOfC1SubStates;
}

/* Number of C2 sub-states supported for MWAIT. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_EDX8_11_NumberOfC2SubStatesSupportedForMWAIT()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int numberOfC2SubStates = ExtractBits(cpuInfo[3], 8, 4);

    return numberOfC2SubStates;
}

/* Number of C3 sub-states supported for MWAIT. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_EDX12_15_NumberOfC3SubStatesSupportedForMWAIT()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int numberOfC3SubStates = ExtractBits(cpuInfo[3], 12, 4);

    return numberOfC3SubStates;
}

/* Number of C4 sub-states supported for MWAIT. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_EDX16_19_NumberOfC4SubStatesSupportedForMWAIT()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int numberOfC4SubStates = ExtractBits(cpuInfo[3], 16, 4);

    return numberOfC4SubStates;
}

/* Number of C5 sub-states supported for MWAIT. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_EDX20_23_NumberOfC5SubStatesSupportedForMWAIT()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int numberOfC5SubStates = ExtractBits(cpuInfo[3], 20, 4);

    return numberOfC5SubStates;
}

/* Number of C6 sub-states supported for MWAIT. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_EDX24_27_NumberOfC6SubStatesSupportedForMWAIT()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int numberOfC6SubStates = ExtractBits(cpuInfo[3], 24, 4);

    return numberOfC6SubStates;
}

/* Number of C7 sub-states supported for MWAIT. */
extern "C" __declspec(dllexport) int __cdecl GetEAX5_EDX28_31_NumberOfC7SubStatesSupportedForMWAIT()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x5, 0);

    unsigned int numberOfC7SubStates = ExtractBits(cpuInfo[3], 28, 4);

    return numberOfC7SubStates;
}

#pragma endregion

#pragma region EAX=0x00000006: Thermal and Power Management

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000006EAX()
{
    return GetCustom(0x00000006, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000006EBX()
{
    return GetCustom(0x00000006, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000006ECX()
{
    return GetCustom(0x00000006, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000006EDX()
{
    return GetCustom(0x00000006, 0, 3);
}

/* [Thermal/power management feature bits in EAX]. */

/* Digital Thermal Sensor capability - (DTS). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX0_DTSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int dtsSupported = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)dtsSupported;
}

/* Intel Turbo Boost Technology capability - (TURBO_BOOST). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX1_TURBO_BOOSTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int turboBoostSupported = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)turboBoostSupported;
}

/* Always Running APIC Timer capability  - (ARAT). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX2_ARATIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int aratSupported = ExtractBits(cpuInfo[0], 2, 1);

    return (bool)aratSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX3_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 3, 1);

    return (bool)reserved;
}

/* Power Limit Notification capability - (PLN). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX4_PowerLimitNotificationCapability_PLNIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int plnSupported = ExtractBits(cpuInfo[0], 4, 1);

    return (bool)plnSupported;
}

/* Extended Clock Modulation Duty capability - (ECMD). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX5_ExtendedClockModulationDutyCapability_ECMDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int ecmdSupported = ExtractBits(cpuInfo[0], 5, 1);

    return (bool)ecmdSupported;
}

/* Package Thermal Management capability - (PTM). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX6_PackageThermalManagementCapability_PTMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int ptmSupported = ExtractBits(cpuInfo[0], 6, 1);

    return (bool)ptmSupported;
}

/* Hardware-controlled Performance States. MSRs added: IA32_PM_ENABLE(770h), IA32_HWP_CAPABILITIES(771h), IA32_HWP_REQUEST(774h), IA32_HWP_STATUS(777h) - (HWP). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX7_HardwareControlledPerformanceStatesCapability_HWPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hwpSupported = ExtractBits(cpuInfo[0], 7, 1);

    return (bool)hwpSupported;
}

/* HWP notification of dynamic guaranteed performance change - IA32_HWP_INTERRUPT(773h) MSR - (HWP_Notification). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX8_HWPNotificationCapability_HWP_NotificationIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hwpNotificationSupported = ExtractBits(cpuInfo[0], 8, 1);

    return (bool)hwpNotificationSupported;
}

/* HWP Activity Window control - bits 41:32 of IA32_HWP_REQUEST MSR - (HWP_Activity_Window). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX9_HWPActivityWindowCapability_HWP_Activity_WindowIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hwpActivityWindowSupported = ExtractBits(cpuInfo[0], 9, 1);

    return (bool)hwpActivityWindowSupported;
}

/* HWP Energy/performance preference control - bits 31:24 of IA32_HWP_REQUEST MSR - (HWP_Energy_Performance_Preference). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX10_HWPEnergyPerformancePreferenceCapability_HWP_Energy_Performance_PreferenceIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hwpEnergyPerformancePreferenceSupported = ExtractBits(cpuInfo[0], 10, 1);

    return (bool)hwpEnergyPerformancePreferenceSupported;
}

/* HWP Package-level control - IA32_HWP_REQUEST_PKG(772h) MSR - (HWP_Package_Level_Request). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX11_HWPPackageLevelRequestCapability_HWP_Package_Level_RequestIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hwpPackageLevelRequestSupported = ExtractBits(cpuInfo[0], 11, 1);

    return (bool)hwpPackageLevelRequestSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX12_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 12, 1);

    return (bool)reserved;
}

/* Hardware Duty Cycling supported. MSRs added: IA32_PKG_HDC_CTL(DB0h), IA32_PM_CTL1(DB1h), IA32_THREAD_STALL(DB2h) - (HDC). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX13_HardwareDutyCyclingCapability_HDCIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hdcSupported = ExtractBits(cpuInfo[0], 13, 1);

    return (bool)hdcSupported;
}

/* Intel Turbo Boost Max Technology 3.0 available - (TURBO_BOOST_MAX). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX14_IntelTurboBoostMaxTechnology30Availability_TURBO_BOOST_MAXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int turboBoostMaxSupported = ExtractBits(cpuInfo[0], 14, 1);

    return (bool)turboBoostMaxSupported;
}

/* Interrupts upon changes to IA32_HWP_CAPABILITIES.Highest_Performance (bits 7:0) supported - (HWP_CAP). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX15_HWP_CAPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hwpCapSupported = ExtractBits(cpuInfo[0], 15, 1);

    return (bool)hwpCapSupported;
}

/* HWP PECI override supported - bits 63:60 of IA32_HWP_PECI_REQUEST_INFO(775h) MSR - (HWP_PECI_OVERRIDE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX16_HWP_PECI_OVERRIDEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hwpPeciOverrideSupported = ExtractBits(cpuInfo[0], 16, 1);

    return (bool)hwpPeciOverrideSupported;
}

/* Flexible HWP - bits 63:59 of IA32_HWP_REQUEST MSR - (FLEXIBLE_HWP). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX17_FlexibleHWPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int flexibleHwpSupported = ExtractBits(cpuInfo[0], 17, 1);

    return (bool)flexibleHwpSupported;
}

/* Fast access mode for IA32_HWP_REQUEST MSR supported - (HWP_REQUEST_FAST_ACCESS). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX18_HWP_REQUEST_FAST_ACCESSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hwpRequestFastAccessSupported = ExtractBits(cpuInfo[0], 18, 1);

    return (bool)hwpRequestFastAccessSupported;
}

/* Hardware Feedback Interface. Added MSRs: IA32_HW_FEEDBACK_PTR(17D0h), IA32_HW_FEEDBACK_CONFIG(17D1h) (bit 0 enables HFI, bit 1 enables Intel Thread Director) - (HW_FEEDBACK). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX19_HW_FEEDBACKIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hwFeedbackSupported = ExtractBits(cpuInfo[0], 19, 1);

    return (bool)hwFeedbackSupported;
}

/* IA32_HWP_REQUEST of idle logical processor ignored when only one of two logical processors that share a physical processor is active. - (HWP_REQUEST_IGNORE_IDLE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX20_HWP_REQUEST_IGNORE_IDLEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hwpRequestIgnoreIdleSupported = ExtractBits(cpuInfo[0], 20, 1);

    return (bool)hwpRequestIgnoreIdleSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX21_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 21, 1);

    return (bool)reserved;
}

/* IA32_HWP_CTL(776h) MSR supported - (HWP Control MSR). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX22_HWP_CTLIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hwpCtlSupported = ExtractBits(cpuInfo[0], 22, 1);

    return (bool)hwpCtlSupported;
}

/* Intel Thread Director supported. Added MSRs: IA32_THREAD_FEEDBACK_CHAR(17D2h), IA32_HW_FEEDBACK_THREAD_CONFIG(17D4h) - (THREAD_DIRECTOR). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX23_THREAD_DIRECTORIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int threadDirectorSupported = ExtractBits(cpuInfo[0], 23, 1);

    return (bool)threadDirectorSupported;
}

/* (IA32_THERM_INTERRUPT MSR bit 25 supported). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX24_IA32_THERM_INTERRUPTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int ia32ThermInterruptSupported = ExtractBits(cpuInfo[0], 24, 1);

    return (bool)ia32ThermInterruptSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 25, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 26, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 27, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 28, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 29, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 30, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EAX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 31, 1);

    return (bool)reserved;
}

/* Thermal / power management feature fields in EBX, ECX and EDX. */
/* Number of Interrupt Thresholds in Digital Thermal Sensor: EBX Bits 3:0. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000006_EBX0_3_NumberOfInterruptThresholdsInDigitalThermalSensor()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int numberOfInterruptThresholdsInDigitalThermalSensor = ExtractBits(cpuInfo[1], 0, 4);

    return numberOfInterruptThresholdsInDigitalThermalSensor;
}

/* Reserved: EBX Bits 31:4. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000006_EBX4_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 4, 27);

    return reserved;
}

/* Effective frequency interface supported - IA32_MPERF(0E7h) and IA32_APERF(0E8h) MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006ECX0_EffectiveFrequencyInterfaceIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int effectiveFrequencyInterfaceSupported = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)effectiveFrequencyInterfaceSupported;
}

/* ACNT2 Capability supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006ECX1_ACNT2CapabilityIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int acnt2CapabilitySupported = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)acnt2CapabilitySupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006ECX2_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 2, 1);

    return (bool)reserved;
}

/* Performance-Energy Bias capability - IA32_ENERGY_PERF_BIAS(1B0h) MSR. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006ECX3_PerformanceEnergyBiasCapabilityMSRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int performanceEnergyBiasCapabilityMSRSupported = ExtractBits(cpuInfo[2], 3, 1);

    return (bool)performanceEnergyBiasCapabilityMSRSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000006ECX4_7_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 4, 4);

    return reserved;
}

/* Number of Intel Thread Director classes supported by hardware. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000006ECX8_15_NumberOfIntelThreadDirectorClasses()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int numberOfIntelThreadDirectorClasses = ExtractBits(cpuInfo[2], 8, 8);

    return numberOfIntelThreadDirectorClasses;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000006ECX16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 16, 16);

    return reserved;
}

/* Hardware Feedback reporting: Performance Capability Reporting supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EDX0_HardwareFeedbackReportingPerformanceCapabilityReportingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hardwareFeedbackReportingPerformanceCapabilityReportingSupported = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)hardwareFeedbackReportingPerformanceCapabilityReportingSupported;
}

/* Hardware Feedback reporting: Efficiency Capability Reporting supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EDX1_HardwareFeedbackReportingEfficiencyCapabilityReportingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int hardwareFeedbackReportingEfficiencyCapabilityReportingSupported = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)hardwareFeedbackReportingEfficiencyCapabilityReportingSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000006EDX2_7_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 2, 6);

    return (bool)reserved;
}

/* Size of Hardware Feedback interface structure (in units of 4 KiB) minus 1. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000006EDX8_11_SizeOfHardwareFeedbackInterfaceStructure()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int sizeOfHardwareFeedbackInterfaceStructure = ExtractBits(cpuInfo[3], 8, 4);

    return sizeOfHardwareFeedbackInterfaceStructure;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000006EDX12_15_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 12, 4);

    return reserved;
}

/* Index of this logical processor's row in hardware feedback interface structure. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000006EDX16_31_IndexOfThisLogicalProcessorsRowInHardwareFeedbackInterfaceStructure()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000006, 0);

    unsigned int indexOfThisLogicalProcessorsRowInHardwareFeedbackInterfaceStructure = ExtractBits(cpuInfo[3], 16, 16);

    return indexOfThisLogicalProcessorsRowInHardwareFeedbackInterfaceStructure;
}

#pragma endregion

#pragma region EAX=0x00000007, ECX=0x00000000: Extended Features

/* Returns the maximum ECX value for EAX=7 in EAX. */
extern "C" __declspec(dllexport) char* __cdecl GetEAX7ECX0EAX()
{
    return GetCustom(0x00000007, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX7ECX0EBX()
{
    return GetCustom(0x00000007, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX7ECX0ECX()
{
    return GetCustom(0x00000007, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX7ECX0EDX()
{
    return GetCustom(0x00000007, 0, 3);
}

/* EAX=7, ECX=0: Extended Features. */
/* EBX. */
/* Access to base of %fs and %gs - (fsgsbase). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX0_FSGSBaseIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int fsgsbaseSupported = ExtractBits(cpuInfo[1], 0, 1);

    return (bool)fsgsbaseSupported;
}

/* IA32_TSC_ADJUST MSR - (tsc_adjust). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX1_TSCAdjustIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int tscAdjustSupported = ExtractBits(cpuInfo[1], 1, 1);

    return (bool)tscAdjustSupported;
}

/* Software Guard Extensions - (sgx). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX2_SGXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int sgxSupported = ExtractBits(cpuInfo[1], 2, 1);

    return (bool)sgxSupported;
}

/* Bit Manipulation Instruction Set 1 - (bmi1). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX3_BMI1IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int bmi1Supported = ExtractBits(cpuInfo[1], 3, 1);

    return (bool)bmi1Supported;
}

/* TSX Hardware Lock Elision - (hle). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX4_HLEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int hleSupported = ExtractBits(cpuInfo[1], 4, 1);

    return (bool)hleSupported;
}

/* Advanced Vector Extensions 2 - (avx2). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX5_AVX2IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx2Supported = ExtractBits(cpuInfo[1], 5, 1);

    return (bool)avx2Supported;
}

/* x87 FPU data pointer register updated on exceptions only - (fdp-excptn-only). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX6_FDPExcptnOnlyIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int fdpExcptnOnlySupported = ExtractBits(cpuInfo[1], 6, 1);

    return (bool)fdpExcptnOnlySupported;
}

/* Supervisor Mode Execution Prevention - (smep). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX7_SMEPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int smepSupported = ExtractBits(cpuInfo[1], 7, 1);

    return (bool)smepSupported;
}

/* Bit Manipulation Instruction Set 2 - (bmi2). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX8_BMI2IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int bmi2Supported = ExtractBits(cpuInfo[1], 8, 1);

    return (bool)bmi2Supported;
}

/* Enhanced REP MOVSB/STOSB - (erms). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX9_ERMSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int ermsSupported = ExtractBits(cpuInfo[1], 9, 1);

    return (bool)ermsSupported;
}

/* INVPCID instruction - (invpcid). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX10_INVPCIDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int invpcidSupported = ExtractBits(cpuInfo[1], 10, 1);

    return (bool)invpcidSupported;
}

/* TSX Restricted Transactional Memory - (rtm). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX11_RTMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int rtmSupported = ExtractBits(cpuInfo[1], 11, 1);

    return (bool)rtmSupported;
}

/* Intel Resource Director (RDT) Monitoring or AMD Platform QOS Monitoring - (rdt-m/pqm). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX12_RDTMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int rdtmSupported = ExtractBits(cpuInfo[1], 12, 1);

    return (bool)rdtmSupported;
}

/* x87 FPU CS and DS deprecated - (fcs_fds_­deprecation). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX13_FCSFDSDeprecationIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int fcs_fds_deprecationSupported = ExtractBits(cpuInfo[1], 13, 1);

    return (bool)fcs_fds_deprecationSupported;
}

/* Intel MPX (Memory Protection Extensions) - (mpx). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX14_MPXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int mpxSupported = ExtractBits(cpuInfo[1], 14, 1);

    return (bool)mpxSupported;
}

/* Intel Resource Director (RDT) Allocation or AMD Platform QOS Enforcement - (rdt-a/pqe). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX15_RDTAIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int rdtASupported = ExtractBits(cpuInfo[1], 15, 1);

    return (bool)rdtASupported;
}

/* AVX-512 Foundation - (avx512-f). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX16_AVX512FIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512fSupported = ExtractBits(cpuInfo[1], 16, 1);

    return (bool)avx512fSupported;
}

/* AVX-512 Doubleword and Quadword Instructions - (avx512-dq). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX17_AVX512DQIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512dqSupported = ExtractBits(cpuInfo[1], 17, 1);

    return (bool)avx512dqSupported;
}

/* RDSEED instruction - (rdseed). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX18_RDSEEDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int rdseedSupported = ExtractBits(cpuInfo[1], 18, 1);

    return (bool)rdseedSupported;
}

/* Intel ADX (Multi-Precision Add-Carry Instruction Extensions) - (adx). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX19_ADXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int adxSupported = ExtractBits(cpuInfo[1], 19, 1);

    return (bool)adxSupported;
}

/* Supervisor Mode Access Prevention - (smap). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX20_SMAPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int smapSupported = ExtractBits(cpuInfo[1], 20, 1);

    return (bool)smapSupported;
}

/* AVX-512 Integer Fused Multiply-Add Instructions - (avx512-ifma). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX21_AVX512IFMAIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512ifmaSupported = ExtractBits(cpuInfo[1], 21, 1);

    return (bool)avx512ifmaSupported;
}

/* (PCOMMIT instruction, deprecated) - (pcommit). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX22_PCOMMITIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int pcommitSupported = ExtractBits(cpuInfo[1], 22, 1);

    return (bool)pcommitSupported;
}

/* CLFLUSHOPT instruction - (clflushopt). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX23_CLFLUSHOPTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int clflushoptSupported = ExtractBits(cpuInfo[1], 23, 1);

    return (bool)clflushoptSupported;
}

/* CLWB (Cache line writeback) instruction - (clwb). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX24_CLWBIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int clwbSupported = ExtractBits(cpuInfo[1], 24, 1);

    return (bool)clwbSupported;
}

/* Intel Processor Trace - (pt). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX25_PTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int ptSupported = ExtractBits(cpuInfo[1], 25, 1);

    return (bool)ptSupported;
}

/* AVX-512 Prefetch Instructions - (avx512-pf). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX26_AVX512PFIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512pfSupported = ExtractBits(cpuInfo[1], 26, 1);

    return (bool)avx512pfSupported;
}

/* AVX-512 Exponential and Reciprocal Instructions - (avx512-er). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX27_AVX512ERIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512erSupported = ExtractBits(cpuInfo[1], 27, 1);

    return (bool)avx512erSupported;
}

/* AVX-512 Conflict Detection Instructions - (avx512-cd). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX28_AVX512CDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512cdSupported = ExtractBits(cpuInfo[1], 28, 1);

    return (bool)avx512cdSupported;
}

/* SHA-1 and SHA-256 extensions - (sha). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX29_SHAIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int shaSupported = ExtractBits(cpuInfo[1], 29, 1);

    return (bool)shaSupported;
}

/* AVX-512 Byte and Word Instructions - (avx512-bw). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX30_AVX512BWIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512bwSupported = ExtractBits(cpuInfo[1], 30, 1);

    return (bool)avx512bwSupported;
}

/* AVX-512 Vector Length Extensions - (avx512-vl). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EBX31_AVX512VLIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512vlSupported = ExtractBits(cpuInfo[1], 31, 1);

    return (bool)avx512vlSupported;
}

/* ECX. */
/* PREFETCHWT1 instruction - (prefetchwt1). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX0_PREFETCHWT1IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int prefetchwt1Supported = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)prefetchwt1Supported;
}

/* AVX-512 Vector Bit Manipulation Instructions - (avx512-vbmi). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX1_AVX512VBMIIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512vbmiSupported = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)avx512vbmiSupported;
}

/* User-mode Instruction Prevention - (umip). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX2_UMIPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int umipSupported = ExtractBits(cpuInfo[2], 2, 1);

    return (bool)umipSupported;
}

/* Memory Protection Keys for User-mode pages - (pku). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX3_PKUIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int pkuSupported = ExtractBits(cpuInfo[2], 3, 1);

    return (bool)pkuSupported;
}

/* PKU enabled by OS - (ospke). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX4_OSPKEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int ospkeSupported = ExtractBits(cpuInfo[2], 4, 1);

    return (bool)ospkeSupported;
}

/* Timed pause and user-level monitor/wait instructions (TPAUSE, UMONITOR, UMWAIT) - (waitpkg). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX5_WAITPKGIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int waitpkgSupported = ExtractBits(cpuInfo[2], 5, 1);

    return (bool)waitpkgSupported;
}

/* AVX-512 Vector Bit Manipulation Instructions 2 - (avx512-vbmi2). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX6_AVX512VBMI2IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512vbmi2Supported = ExtractBits(cpuInfo[2], 6, 1);

    return (bool)avx512vbmi2Supported;
}

/* Control flow enforcement (CET): shadow stack (SHSTK alternative name) - (cet_ss/shstk). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX7_CETSSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int cetssSupported = ExtractBits(cpuInfo[2], 7, 1);

    return (bool)cetssSupported;
}

/* Galois Field instructions - (gfni). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX8_GFNIIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int gfniSupported = ExtractBits(cpuInfo[2], 8, 1);

    return (bool)gfniSupported;
}

/* Vector AES instruction set (VEX-256/EVEX) - (vaes). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX9_VAESIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int vaesSupported = ExtractBits(cpuInfo[2], 9, 1);

    return (bool)vaesSupported;
}

/* CLMUL instruction set (VEX-256/EVEX) - (vpclmulqdq). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX10_VPCLMULQDQIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int vpclmulqdqSupported = ExtractBits(cpuInfo[2], 10, 1);

    return (bool)vpclmulqdqSupported;
}

/* AVX-512 Vector Neural Network Instructions - (avx512-vnni). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX11_AVX512VNNIIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512vnniSupported = ExtractBits(cpuInfo[2], 11, 1);

    return (bool)avx512vnniSupported;
}

/* AVX-512 BITALG instructions - (avx512-bitalg). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX12_AVX512BITALGIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512bitalgSupported = ExtractBits(cpuInfo[2], 12, 1);

    return (bool)avx512bitalgSupported;
}

/* Total Memory Encryption MSRs available - (tme_en). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX13_TME_ENIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int tme_enSupported = ExtractBits(cpuInfo[2], 13, 1);

    return (bool)tme_enSupported;
}

/* AVX-512 Vector Population Count Double and Quad-word - (avx512-vpopcntdq). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX14_AVX512VPOPCNTDQIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512vpopcntdqSupported = ExtractBits(cpuInfo[2], 14, 1);

    return (bool)avx512vpopcntdqSupported;
}

/* ? - (fzm). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX15_FZMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int fzmSupported = ExtractBits(cpuInfo[2], 15, 1);

    return (bool)fzmSupported;
}

/* 5-level paging (57 address bits) - (la57). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX16_LA57IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int la57Supported = ExtractBits(cpuInfo[2], 16, 1);

    return (bool)la57Supported;
}

/* The value of userspace MPX Address-Width Adjust used by the BNDLDX and BNDSTX Intel MPX instructions in 64-bit mode - (mawau). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX17_MAWAUIsSupported1()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int mawauSupported = ExtractBits(cpuInfo[2], 17, 1);

    return (bool)mawauSupported;
}

/* The value of userspace MPX Address-Width Adjust used by the BNDLDX and BNDSTX Intel MPX instructions in 64-bit mode - (mawau). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX18_MAWAUIsSupported2()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int mawauSupported = ExtractBits(cpuInfo[2], 18, 1);

    return (bool)mawauSupported;
}

/* The value of userspace MPX Address-Width Adjust used by the BNDLDX and BNDSTX Intel MPX instructions in 64-bit mode - (mawau). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX19_MAWAUIsSupported3()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int mawauSupported = ExtractBits(cpuInfo[2], 19, 1);

    return (bool)mawauSupported;
}

/* The value of userspace MPX Address-Width Adjust used by the BNDLDX and BNDSTX Intel MPX instructions in 64-bit mode - (mawau). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX20_MAWAUIsSupported4()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int mawauSupported = ExtractBits(cpuInfo[2], 20, 1);

    return (bool)mawauSupported;
}

/* The value of userspace MPX Address-Width Adjust used by the BNDLDX and BNDSTX Intel MPX instructions in 64-bit mode - (mawau). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX21_MAWAUIsSupported5()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int mawauSupported = ExtractBits(cpuInfo[2], 21, 1);

    return (bool)mawauSupported;
}

/* RDPID (Read Processor ID) instruction and IA32_TSC_AUX MSR - (rdpid). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX22_RDPIDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int rdpidSupported = ExtractBits(cpuInfo[2], 22, 1);

    return (bool)rdpidSupported;
}

/* AES Key Locker - (kl). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX23_KLIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int klSupported = ExtractBits(cpuInfo[2], 23, 1);

    return (bool)klSupported;
}

/* Bus lock debug exceptions - (bus-lock-detect). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX24_BusLockDetectIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int busLockDetectSupported = ExtractBits(cpuInfo[2], 24, 1);

    return (bool)busLockDetectSupported;
}

/* CLDEMOTE (Cache line demote) instruction - (cldemote). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX25_CLDEMOTEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int cldemoteSupported = ExtractBits(cpuInfo[2], 25, 1);

    return (bool)cldemoteSupported;
}

/* ? - (mprr). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX26_MPRRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int mprSupported = ExtractBits(cpuInfo[2], 26, 1);

    return (bool)mprSupported;
}

/* MOVDIRI instruction - (movdiri). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX27_MOVDIRIIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int movdiriSupported = ExtractBits(cpuInfo[2], 27, 1);

    return (bool)movdiriSupported;
}

/* MOVDIR64B (64-byte direct store) instruction - (movdir64b). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX28_MOVDIR64BIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int movdir64bSupported = ExtractBits(cpuInfo[2], 28, 1);

    return (bool)movdir64bSupported;
}

/* Enqueue Stores and EMQCMD/EMQCMDS instructions - (enqcmd). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX29_ENQCMDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int enqcmdSupported = ExtractBits(cpuInfo[2], 29, 1);

    return (bool)enqcmdSupported;
}

/* SGX Launch Configuration - (sgx-lc). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX30_SGXLcIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int sgxlcSupported = ExtractBits(cpuInfo[2], 30, 1);

    return (bool)sgxlcSupported;
}

/* Protection keys for supervisor-mode pages - (pks). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_ECX31_PKSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int pksSupported = ExtractBits(cpuInfo[2], 31, 1);

    return (bool)pksSupported;
}

/* EDX. */
/* ? - (sgx-tem). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX0_SGXTEMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int sgxtemSupported = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)sgxtemSupported;
}

/* Attestation Services for Intel SGX - (sgx-keys). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX1_SGXKEYIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int sgxkeysSupported = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)sgxkeysSupported;
}

/* AVX-512 4-register Neural Network Instructions - (avx512-4vnniw). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX2_AVX5124VNNIIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx5124vnniSupported = ExtractBits(cpuInfo[3], 2, 1);

    return (bool)avx5124vnniSupported;
}

/* AVX-512 4-register Multiply Accumulation Single precision - (avx512-4fmaps). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX3_AVX5124FMAPSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx5124fmapsSupported = ExtractBits(cpuInfo[3], 3, 1);

    return (bool)avx5124fmapsSupported;
}

/* Fast Short REP MOVSB - (fsrm). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX4_FSRMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int fsrmSupported = ExtractBits(cpuInfo[3], 4, 1);

    return (bool)fsrmSupported;
}

/* User Inter-processor Interrupts - (uintr). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX5_UINTRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int uintrSupported = ExtractBits(cpuInfo[3], 5, 1);

    return (bool)uintrSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX6_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 6, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX7_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 7, 1);

    return (bool)reservedSupported;
}

/* AVX-512 vector intersection instructions on 32/64-bit integers - (avx512-vp2intersect). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX8_AVX512VP2INTERSECTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512vp2intersectSupported = ExtractBits(cpuInfo[3], 8, 1);

    return (bool)avx512vp2intersectSupported;
}

/* Special Register Buffer Data Sampling Mitigations - (srbds-ctrl). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX9_SRBDSCtrlIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int srbdsCtrlSupported = ExtractBits(cpuInfo[3], 9, 1);

    return (bool)srbdsCtrlSupported;
}

/* VERW instruction clears CPU buffers - (md-clear). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX10_MDClearIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int mdClearSupported = ExtractBits(cpuInfo[3], 10, 1);

    return (bool)mdClearSupported;
}

/* All TSX transactions are aborted - (rtm-always-abort). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX11_RTMAlwaysAbortIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int rtmAlwaysAbortSupported = ExtractBits(cpuInfo[3], 11, 1);

    return (bool)rtmAlwaysAbortSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX12_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 12, 1);

    return (bool)reservedSupported;
}

/* TSX_FORCE_ABORT (MSR 0x10f) is available - (rtm-force-abort). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX13_RTMForceAbortIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int rtmForceAbortSupported = ExtractBits(cpuInfo[3], 13, 1);

    return (bool)rtmForceAbortSupported;
}

/* SERIALIZE instruction - (serialize). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX14_SERIALIZEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int serializeSupported = ExtractBits(cpuInfo[3], 14, 1);

    return (bool)serializeSupported;
}

/* Mixture of CPU types in processor topology (e.g. Alder Lake) - (hybrid). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX15_HYBRIDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int hybridSupported = ExtractBits(cpuInfo[3], 15, 1);

    return (bool)hybridSupported;
}

/* TSX load address tracking suspend/resume instructions (TSUSLDTRK and TRESLDTRK) - (tsxldtrk). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX16_TSXLDTRKIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int tsxldtrkSupported = ExtractBits(cpuInfo[3], 16, 1);

    return (bool)tsxldtrkSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX17_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 17, 1);

    return (bool)reservedSupported;
}

/* Platform configuration (Memory Encryption Technologies Instructions) - (pconfig). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX18_PCONFIGIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int pconfigSupported = ExtractBits(cpuInfo[3], 18, 1);

    return (bool)pconfigSupported;
}

/* Architectural Last Branch Records - (lbr). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX19_LBRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int lbrSupported = ExtractBits(cpuInfo[3], 19, 1);

    return (bool)lbrSupported;
}

/* Control flow enforcement (CET): indirect branch tracking - (cet-ibt). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX20_CETIBTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int cetIbtSupported = ExtractBits(cpuInfo[3], 20, 1);

    return (bool)cetIbtSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX21_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 21, 1);

    return (bool)reservedSupported;
}

/* AMX tile computation on bfloat16 numbers - (amx-bf16). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX22_AMXBF16IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int amxBf16Supported = ExtractBits(cpuInfo[3], 22, 1);

    return (bool)amxBf16Supported;
}

/* AVX-512 half-precision floating-point arithmetic instructions - (avx512-fp16). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX23_AVX512FP16IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int avx512fp16Supported = ExtractBits(cpuInfo[3], 23, 1);

    return (bool)avx512fp16Supported;
}

/* AMX tile load/store instructions - (amx-tile). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX24_AMXTILEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int amxTileSupported = ExtractBits(cpuInfo[3], 24, 1);

    return (bool)amxTileSupported;
}

/* AMX tile computation on 8-bit integers - (amx-int8). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX25_AMXINT8IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int amxInt8Supported = ExtractBits(cpuInfo[3], 25, 1);

    return (bool)amxInt8Supported;
}

/* Speculation Control, part of Indirect Branch Control (IBC): Indirect Branch Restricted Speculation (IBRS) and Indirect Branch Prediction Barrier (IBPB) - (ibrs / spec_ctrl). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX26_SPEC_CTRLIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int specCtrlSupported = ExtractBits(cpuInfo[3], 26, 1);

    return (bool)specCtrlSupported;
}

/* Single Thread Indirect Branch Predictor, part of IBC - (stibp). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX27_STIBPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int stibpSupported = ExtractBits(cpuInfo[3], 27, 1);

    return (bool)stibpSupported;
}

/* IA32_FLUSH_CMD MSR - L1D_FLUSH. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX28_L1D_FLUSHIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int l1dFlushSupported = ExtractBits(cpuInfo[3], 28, 1);

    return (bool)l1dFlushSupported;
}

/* IA32_ARCH_CAPABILITIES MSR (lists speculative side channel mitigations) - (arch_­capabilities). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX29_ARCH_CAPABILITIESIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int archCapabilitiesSupported = ExtractBits(cpuInfo[3], 29, 1);

    return (bool)archCapabilitiesSupported;
}

/* IA32_CORE_CAPABILITIES MSR (lists model-specific core capabilities) - (core_­capabilities). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX30_CORE_CAPABILITIESIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int coreCapabilitiesSupported = ExtractBits(cpuInfo[3], 30, 1);

    return (bool)coreCapabilitiesSupported;
}

/* Speculative Store Bypass Disable, as mitigation for Speculative Store Bypass (IA32_SPEC_CTRL) - (ssbd). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX0_EDX31_SSBDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 0);

    unsigned int ssbdSupported = ExtractBits(cpuInfo[3], 31, 1);

    return (bool)ssbdSupported;
}

/* EAX=0x7, ECX=0x1: Extended Features. */
extern "C" __declspec(dllexport) char* __cdecl GetEAX7ECX1EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX7ECX1EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX7ECX1ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX7ECX1EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

/* EAX. */
/* SHA-512 extensions - (sha512). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX0_SHA512IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int sha512Supported = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)sha512Supported;
}

/* SM3 hash extensions - (sm3). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX1_SM3IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int sm3Supported = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)sm3Supported;
}

/* SM4 cipher extensions - (sm4). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX2_SM4IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int sm4Supported = ExtractBits(cpuInfo[0], 2, 1);

    return (bool)sm4Supported;
}

/* Remote Atomic Operations on integers: AADD, AAND, AOR, AXOR instructions - (rao-int). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX3_RAO_INTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int raoIntSupported = ExtractBits(cpuInfo[0], 3, 1);

    return (bool)raoIntSupported;
}

/* AVX Vector Neural Network Instructions (VNNI) (VEX encoded) - (avx-vnni). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX4_AVX_VNNIIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int avxVnniSupported = ExtractBits(cpuInfo[0], 4, 1);

    return (bool)avxVnniSupported;
}

/* AVX-512 instructions for bfloat16 numbers - (avx512-bf16). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX5_AVX512_BF16IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int avx512Bf16Supported = ExtractBits(cpuInfo[0], 5, 1);

    return (bool)avx512Bf16Supported;
}

/* Linear Address Space Separation (CR4 bit 27) - (lass). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX6_LASSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int lassSupported = ExtractBits(cpuInfo[0], 6, 1);

    return (bool)lassSupported;
}

/* CMPccXADD instructions - (cmpccxadd). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX7_CMPCCXADDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int cmpccxaddSupported = ExtractBits(cpuInfo[0], 7, 1);

    return (bool)cmpccxaddSupported;
}

/* Architectural Performance Monitoring Extended Leaf (EAX=23h) - (archperf­monext). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX8_ARCHPERFMONEXTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int archperfMonextSupported = ExtractBits(cpuInfo[0], 8, 1);

    return (bool)archperfMonextSupported;
}

/* ? - (dedup). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX9_DEDUPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int dedupSupported = ExtractBits(cpuInfo[0], 9, 1);

    return (bool)dedupSupported;
}

/* Fast zero-length REP MOVSB - (fzrm). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX10_FZRMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int fzrmSupported = ExtractBits(cpuInfo[0], 10, 1);

    return (bool)fzrmSupported;
}

/* Fast short REP STOSB - (fsrs). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX11_FSRSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int fsrsSupported = ExtractBits(cpuInfo[0], 11, 1);

    return (bool)fsrsSupported;
}

/* Fast short REP CMPSB and REP SCASB - (rsrcs). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX12_RSRCSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int rsrcsSupported = ExtractBits(cpuInfo[0], 12, 1);

    return (bool)rsrcsSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX13_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 13, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX14_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 14, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX15_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 15, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 16, 1);

    return (bool)reservedSupported;
}

/* Flexible Return and Event Delivery - (fred). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX17_FREDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int fredSupported = ExtractBits(cpuInfo[0], 17, 1);

    return (bool)fredSupported;
}

/* LKGS Instruction - (lkgs). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX18_LKGSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int lkgsSupported = ExtractBits(cpuInfo[0], 18, 1);

    return (bool)lkgsSupported;
}

/* WRMSRNS instruction (non-serializing write to MSRs) - (wrmsrns). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX19_WRMSRNSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int wrmsrnsSupported = ExtractBits(cpuInfo[0], 19, 1);

    return (bool)wrmsrnsSupported;
}

/* NMI source reporting - (nmi_src). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX20_NMI_SRCIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int nmi_srcSupported = ExtractBits(cpuInfo[0], 20, 1);

    return (bool)nmi_srcSupported;
}

/* AMX instructions for FP16 numbers - (amx-fp16). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX21_AMX_FP16IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int amx_fp16Supported = ExtractBits(cpuInfo[0], 21, 1);

    return (bool)amx_fp16Supported;
}

/* HRESET instruction, IA32_HRESET_ENABLE (17DAh) MSR, and Processor History Reset Leaf (EAX=20h) - (hreset). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX22_HRESETIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int hresetSupported = ExtractBits(cpuInfo[0], 22, 1);

    return (bool)hresetSupported;
}

/* AVX IFMA instructions - (avx-ifma). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX23_AVX_IFMAIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int avx_ifmaSupported = ExtractBits(cpuInfo[0], 23, 1);

    return (bool)avx_ifmaSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 24, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 25, 1);

    return (bool)reservedSupported;
}

/* Linear Address Masking - (lam). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX26_LAMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int lamSupported = ExtractBits(cpuInfo[0], 26, 1);

    return (bool)lamSupported;
}

/* RDMSRLIST and WRMSRLIST instructions, and the IA32_BARRIER (02Fh) MSR - (msrlist). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX27_MSRListIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int msrlistSupported = ExtractBits(cpuInfo[0], 27, 1);

    return (bool)msrlistSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 28, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 29, 1);

    return (bool)reservedSupported;
}

/* If 1, supports INVD instruction execution prevention after BIOS Done. - (invd_­disable_­post_­bios_done). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX30_INVD_DISABLE_POST_BIOS_DONEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int invd_­disable_­post_­bios_doneSupported = ExtractBits(cpuInfo[0], 30, 1);

    return (bool)invd_­disable_­post_­bios_doneSupported;
}

/* MOVRS and PREFETCHRST2 instructions supported (memory read/prefetch with read-shared hint) - (MOVRS). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EAX31_MOVRSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int movrsSupported = ExtractBits(cpuInfo[0], 31, 1);

    return (bool)movrsSupported;
}

/* EBX. */
/* Intel PPIN (Protected Processor Inventory Number): IA32_PPIN_CTL (04Eh) and IA32_PPIN (04Fh) MSRs. - (ppin). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX0_PPINIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int ppinSupported = ExtractBits(cpuInfo[1], 0, 1);

    return (bool)ppinSupported;
}

/* Total Storage Encryption: PBNDKB instruction and TSE_CAPABILITY (9F1h) MSR. - (pbndkb). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX1_PBNDKBIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int pbndkbSupported = ExtractBits(cpuInfo[1], 1, 1);

    return (bool)pbndkbSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX2_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 2, 1);

    return (bool)reservedSupported;
}

/* If 1, then bit 22 of IA32_MISC_ENABLE cannot be set to 1 to limit the value returned by CPUID.(EAX=0):EAX[7:0]. - (CPUID­MAXVAL_­LIM_RMV). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX3_CPUIDMAXVAL_LIM_RMVIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int cpuid_maxval_lim_rmvSupported = ExtractBits(cpuInfo[1], 3, 1);

    return (bool)cpuid_maxval_lim_rmvSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX4_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 4, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX5_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 5, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX6_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 6, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX7_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 7, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX8_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 8, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX9_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 9, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX10_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 10, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX11_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 11, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX12_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 12, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX13_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 13, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX14_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 14, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX15_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 15, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 16, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX17_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 17, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX18_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 18, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX19_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 19, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX20_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 20, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX21_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 21, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX22_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 22, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX23_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 23, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 24, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 25, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 26, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 27, 1);

    return (bool)reservedSupported;
}

/* Reserved / ? - (mpsadbw_512). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX28_Reserved_MPSADBW_512IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reserved_mpsadbw_512Supported = ExtractBits(cpuInfo[1], 28, 1);

    return (bool)reserved_mpsadbw_512Supported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 29, 1);

    return (bool)reservedSupported;
}

/* Reserved / ? - (avx512-rao-fp). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX30_Reserved_AVX512_RAO_FPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reserved_avx512_rao_fpSupported = ExtractBits(cpuInfo[1], 30, 1);

    return (bool)reserved_avx512_rao_fpSupported;
}

/* Reserved / ? - (avx512-rao-fp). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EBX31_Reserved_AVX512_RAO_FPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reserved_avx512_rao_fpSupported = ExtractBits(cpuInfo[1], 31, 1);

    return (bool)reserved_avx512_rao_fpSupported;
}

/* ECX. */
/* Asymmetric RDT Monitoring capability - (RDT_M_­ASYM). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX0_RDT_M_ASYMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int rdt_m_asymSupported = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)rdt_m_asymSupported;
}

/* Asymmetric RDT Monitoring capability - (RDT_M_­ASYM). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX1_RDT_M_ASYMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int rdt_m_asymSupported = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)rdt_m_asymSupported;
}

/* Reserved / (X86S, cancelled) - (legacy_­reduced_­isa). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX2_Reserved_LEGACY_REDUCED_ISAIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reserved_legacy_reducde_isaSupported = ExtractBits(cpuInfo[2], 2, 1);

    return (bool)reserved_legacy_reducde_isaSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX3_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 3, 1);

    return (bool)reservedSupported;
}

/* 64-bit SIPI (Startup InterProcessor Interrupt) (part of cancelled X86S) - (sipi64). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX4_SIPI64IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int sipi64Supported = ExtractBits(cpuInfo[2], 4, 1);

    return (bool)sipi64Supported;
}

/* Immediate forms of the RDMSR and WRMSRNS instructions - (MSR_IMM). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX5_MSR_IMMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int msr_immSupported = ExtractBits(cpuInfo[2], 5, 1);

    return (bool)msr_immSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX6_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 6, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX7_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 7, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX8_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 8, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX9_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 9, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX10_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 10, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX11_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 11, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX12_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 12, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX13_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 13, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX14_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 14, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX15_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 15, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 16, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX17_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 17, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX18_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 18, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX19_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 19, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX20_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 20, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX21_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 21, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX22_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 22, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX23_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 23, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 24, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 25, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 26, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 27, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 28, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 29, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 30, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_ECX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 31, 1);

    return (bool)reservedSupported;
}

/* EDX. */
/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX0_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)reservedSupported;
}

/* Reserved / ? - (avx512-vnni-fp16). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX1_Reserved_AVX512_VNNI_FP16IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reserved_avx512_vnni_fp16Supported = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)reserved_avx512_vnni_fp16Supported;
}

/* Reserved / ? - (avx512-vnni-int8). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX2_Reserved_AVX512_VNNI_INT8IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reserved_avx512_vnni_int8Supported = ExtractBits(cpuInfo[3], 2, 1);

    return (bool)reserved_avx512_vnni_int8Supported;
}

/* Reserved / ? - (avx512-ne-convert). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX3_Reserved_AVX512_NE_CONVERTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reserved_avx512_ne_convertSupported = ExtractBits(cpuInfo[3], 3, 1);

    return (bool)reserved_avx512_ne_convertSupported;
}

/* AVX VNNI INT8 instructions - (avx-vnni-int8). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX4_AVX_VNNI_INT8IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int avx_vnni_int8Supported = ExtractBits(cpuInfo[3], 4, 1);

    return (bool)avx_vnni_int8Supported;
}

/* AVX no-exception FP conversion instructions (bfloat16-FP32 and FP16->FP32) - (avx-ne-convert). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX5_AVX_NE_CONVERTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int avx_ne_convertSupported = ExtractBits(cpuInfo[3], 5, 1);

    return (bool)avx_ne_convertSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX6_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 6, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX7_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 7, 1);

    return (bool)reservedSupported;
}

/* AMX support for "complex" tiles (TCMMIMFP16PS and TCMMRLFP16PS) - (amx-complex). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX8_AMX_COMPLEXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int amx_complexSupported = ExtractBits(cpuInfo[3], 8, 1);

    return (bool)amx_complexSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX9_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 9, 1);

    return (bool)reservedSupported;
}

/* AVX VNNI INT16 instructions - (avx-vnni-int16). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX10_AVX_VNNI_INT16IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int avx_vnni_int16Supported = ExtractBits(cpuInfo[3], 10, 1);

    return (bool)avx_vnni_int16Supported;
}

/* Reserved / ? - (avx512-vnni-int16). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX11_Reserved_AVX512_VNNI_INT16IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reserved_avx512_vnni_int16Supported = ExtractBits(cpuInfo[3], 11, 1);

    return (bool)reserved_avx512_vnni_int16Supported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX12_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 12, 1);

    return (bool)reservedSupported;
}

/* User-timer events: IA32_UINTR_TIMER (1B00h) MSR - (utmr). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX13_UTMRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int utmrSupported = ExtractBits(cpuInfo[3], 13, 1);

    return (bool)utmrSupported;
}

/* Instruction-cache prefetch instructions (PREFETCHIT0 and PREFETCHIT1) - (prefetchi). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX14_PREFETCHIIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int prefetchiSupported = ExtractBits(cpuInfo[3], 14, 1);

    return (bool)prefetchiSupported;
}

/* User-mode MSR access instructions (URDMSR and UWRMSR) - (user_msr). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX15_USER_MSRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int user_msrSupported = ExtractBits(cpuInfo[3], 15, 1);

    return (bool)user_msrSupported;
}

/* Reserved / ? - (avx512-bf16-ne). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX16_Reserved_AVX512_BF16_NEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reserved_avx512_bf16_neSupported = ExtractBits(cpuInfo[3], 16, 1);

    return (bool)reserved_avx512_bf16_neSupported;
}

/* If 1, the UIRET (User Interrupt Return) instruction will set UIF (User Interrupt Flag) to the value of bit 1 of the RFLAGS image popped off the stack. - (uiret-uif-from-rflags). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX17_UIRET_UIF_FROM_RFLAGSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int uiret_uif_from_rflagsSupported = ExtractBits(cpuInfo[3], 17, 1);

    return (bool)uiret_uif_from_rflagsSupported;
}

/* If 1, then Control-Flow Enforcement (CET) Supervisor Shadow Stacks (SSS) are guaranteed not to become prematurely busy as long as shadow stack switching does not cause page faults on the stack being switched to. - (cet-sss). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX18_CET_SSSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int cet_sssSupported = ExtractBits(cpuInfo[3], 18, 1);

    return (bool)cet_sssSupported;
}

/* AVX10 Converged Vector ISA (see also leaf 24h) - (avx10). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX19_AVX10IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int avx10Supported = ExtractBits(cpuInfo[3], 19, 1);

    return (bool)avx10Supported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX20_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 20, 1);

    return (bool)reservedSupported;
}

/* Advanced Performance Extensions, Foundation (adds REX2 and extended EVEX prefix encodings to support 32 GPRs, as well as some new instructions) - (APX_F). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX21_APX_FIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int apx_fSupported = ExtractBits(cpuInfo[3], 21, 1);

    return (bool)apx_fSupported;
}

/* If 1, then trusted execution environment technologies (Intel TDX and Intel SGX) support attestation rooted in the on-chip Security Engine. - (SEC_TEE_­ATTESTATION). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX22_SEC_TEE_ATTESTATIONIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int sec_tee_attestationSupported = ExtractBits(cpuInfo[3], 22, 1);

    return (bool)sec_tee_attestationSupported;
}

/* MWAIT instruction - (mwait). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX23_MWAITIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int mwaitSupported = ExtractBits(cpuInfo[3], 23, 1);

    return (bool)mwaitSupported;
}

/* Static Lockstep Mode (bit 0 of IA32_INTEGRITY_STATUS MSR is available) - (slsm). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX24_SLSMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int slsmSupported = ExtractBits(cpuInfo[3], 24, 1);

    return (bool)slsmSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 25, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 26, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 27, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 28, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 29, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 30, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX7ECX1_EDX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 1);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 31, 1);

    return (bool)reservedSupported;
}

/* EAX=0x7, ECX=0x2: Extended Features. */
extern "C" __declspec(dllexport) char* __cdecl GetEAX00000007ECX2EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 2);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000007ECX2EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 2);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000007ECX2ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 2);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000007ECX2EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x7, 2);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

/* EAX */
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000007ECX2_EAX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    return cpuInfo[0];
}

/* EBX */
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000007ECX2_EBX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    return cpuInfo[1];
}

/* ECX */
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000007ECX2_ECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    return cpuInfo[2];
}

/* EDX. */
/* Fast Store Forwarding Predictor disable supported. (SPEC_CTRL (MSR 48h) bit 7) - (psfd).
 * 0 (PSFD) - SPEC_CTRL.PSF_DIS.
 */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX0_PSFDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int psfdSupported = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)psfdSupported;
}

/* IPRED_DIS controls supported. (SPEC_CTRL bits 3 and 4) IPRED_DIS prevents instructions at an indirect branch target from speculatively executing until the branch target address is resolved. - (ipred_ctrl).
 * 1 (IPRED_CTRL) - SPEC_CTRL.IPRED_DIS_U SPEC_CTRL.IPRED_DIS_S.
 */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX1_IPREDIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int ipredSupported = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)ipredSupported;
}

/* RRSBA behavior disable supported. (SPEC_CTRL bits 5 and 6) - (rrsba_ctrl). 
 * 2 (RRSBA_CTRL) - SPEC_CTRL.RRSBA_DIS_U SPEC_CTRL.RRSBA_DIS_S.
 */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX2_RRSBA_CTRLIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int rrsba_ctrlSupported = ExtractBits(cpuInfo[3], 2, 1);

    return (bool)rrsba_ctrlSupported;
}

/* Data Dependent Prefetcher disable supported. (SPEC_CTRL bit 8) - (ddpd_u).
 * 3 (DDP_CTRL) - SPEC_CTRL.DDP_DIS_U.
 */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX3_DDPD_UIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int ddpd_uSupported = ExtractBits(cpuInfo[3], 3, 1);

    return (bool)ddpd_uSupported;
}

/* BHI_DIS_S behavior[128] enable supported. (SPEC_CTRL bit 10) BHI_DIS_S prevents predicted targets of indirect branches executed in ring 0 / 1 / 2 from being selected based on branch history from branches 
 * executed in ring 3. - (bhi_ctrl).
 * 4 (BHI_CTRL) - SPEC_CTRL.BHI_DIS_S, IBHF.
 */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX4_BHI_CTRLIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int bhi_ctrlSupported = ExtractBits(cpuInfo[3], 4, 1);

    return (bool)bhi_ctrlSupported;
}

/* If set, the processor does not exhibit MXCSR configuration dependent timing. - (mcdt_no).
 * 5 (MCDT_NO) - not affected by MCDT (aka MXCSR Configuration Dependent Timing).
 */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX5_MCDT_NOIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int mcdt_noSupported = ExtractBits(cpuInfo[3], 5, 1);

    return (bool)mcdt_noSupported;
}

/* UC-lock disable feature (with UC-lock exceptions reported as #AC) supported. - (UC_LOCK_DISABLE).
 * 6 (UC_LOCK_DIS) - #AC(4) if MEMORY_CTRL.UC_LK_DIS_XX_EN = 1 (legacy implementation: #GP(0) if CORE_CAPABILITIES.UC_LK_DIS_GP_avl = 1).
 */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX6_UC_LOCK_DISABLEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int uc_lock_disableSupported = ExtractBits(cpuInfo[3], 6, 1);

    return (bool)uc_lock_disableSupported;
}

/* If set, indicates that the MONITOR/UMONITOR instructions are not affected by performance/power issues caused by the instructions exceeding the capacity of an internal monitor tracking table. - (monitor_­mitg_no).
 * 7 (MON_MITG_NO) - not affected by MONITOR/UMONITOR performance or power issues due to the instructions exceeding an internal tracking table's capacity.
 */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX7_MONITOR_MITG_NOIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int monitor_mitg_noSupported = ExtractBits(cpuInfo[3], 7, 1);

    return (bool)monitor_mitg_noSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX8_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 8, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX9_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 9, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX10_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 10, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX11_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 11, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX12_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 12, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX13_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 13, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX14_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 14, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX15_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 15, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 16, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX17_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 17, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX18_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 18, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX19_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 19, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX20_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 20, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX21_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 21, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX22_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 22, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX23_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 23, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 24, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 25, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 26, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 27, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 28, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 29, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 30, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000007ECX2_EDX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000007, 0x00000002);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 31, 1);

    return (bool)reservedSupported;
}

#pragma endregion

#pragma region EAX=0x00000008: Reserved

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000008EAX()
{
    return GetCustom(0x00000008, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000008EBX()
{
    return GetCustom(0x00000008, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000008ECX()
{
    return GetCustom(0x00000008, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000008EDX()
{
    return GetCustom(0x00000008, 0, 3);
}

#pragma endregion

#pragma region EAX=0x00000009: DCA Parameters

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000009EAX()
{
    return GetCustom(0x00000009, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000009EBX()
{
    return GetCustom(0x00000009, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000009ECX()
{
    return GetCustom(0x00000009, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000009EDX()
{
    return GetCustom(0x00000009, 0, 3);
}

extern "C" __declspec(dllexport) int __cdecl GetEAX00000009EAX0_31_ValueOfPlatformDcaCapMsr()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000009, 0);

    return cpuInfo[0];
}

extern "C" __declspec(dllexport) int __cdecl GetEAX00000009EBX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000009, 0);

    return cpuInfo[1];
}

extern "C" __declspec(dllexport) int __cdecl GetEAX00000009ECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000009, 0);

    return cpuInfo[2];
}

extern "C" __declspec(dllexport) int __cdecl GetEAX00000009EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000009, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000000A: Architectural perf mon information

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000AEAX()
{
    return GetCustom(0x0000000A, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000AEBX()
{
    return GetCustom(0x0000000A, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000AECX()
{
    return GetCustom(0x0000000A, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000AEDX()
{
    return GetCustom(0x0000000A, 0, 3);
}

// EAX
/* Revision. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000AEAX0_7_Revision()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int revision = ExtractBits(cpuInfo[0], 0, 8);

    return revision;
}

/* Number of perf mon counters per logical processor. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000AEAX8_15_NumberOfPerfMonCountersPerLogicalProcessor()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int numberOfPerfMonCountersPerLogicalProcessor = ExtractBits(cpuInfo[0], 8, 8);

    return numberOfPerfMonCountersPerLogicalProcessor;
}

/* Bit width of perf mon counter. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000AEAX16_23_BitWidthOfPerfMonCounter()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int bitWidthOfPerfMonCounter = ExtractBits(cpuInfo[0], 16, 8);

    return bitWidthOfPerfMonCounter;
}

/* Length of EBX bit vector. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000AEAX24_31_LengthOfEBXBitVector()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int lengthOfEBXBitVector = ExtractBits(cpuInfo[0], 24, 8);

    return lengthOfEBXBitVector;
}

// EBX
/* Core cycles event unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX0_CoreCyclesEventUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int coreCyclesEventUnavailable = ExtractBits(cpuInfo[1], 0, 1);

    return (bool)coreCyclesEventUnavailable;
}

/* Instructions retired event unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX1_InstructionsRetiredEventUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int instructionsRetiredEventUnavailable = ExtractBits(cpuInfo[1], 1, 1);

    return (bool)instructionsRetiredEventUnavailable;
}

/* Reference cycles event unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX2_ReferenceCyclesEventUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int referenceCyclesEventUnavailable = ExtractBits(cpuInfo[1], 2, 1);

    return (bool)referenceCyclesEventUnavailable;
}

/* Last level cache references event unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX3_LastLevelCacheReferencesEventUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int lastLevelCacheReferencesEventUnavailable = ExtractBits(cpuInfo[1], 3, 1);

    return (bool)lastLevelCacheReferencesEventUnavailable;
}

/* Last level cache misses event unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX4_LastLevelCacheMissesEventUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int lastLevelCacheMissesEventUnavailable = ExtractBits(cpuInfo[1], 4, 1);

    return (bool)lastLevelCacheMissesEventUnavailable;
}

/* Branch instructions retired event unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX5_BranchInstructionsRetiredEventUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int branchInstructionsRetiredEventUnavailable = ExtractBits(cpuInfo[1], 5, 1);

    return (bool)branchInstructionsRetiredEventUnavailable;
}

/* Branch mispredicts retired event unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX6_BranchMispredictsRetiredEventUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int branchMispredictsRetiredEventUnavailable = ExtractBits(cpuInfo[1], 6, 1);

    return (bool)branchMispredictsRetiredEventUnavailable;
}

/* Topdown slots event unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX7_TopdownSlotsEventUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int topdownSlotsEventUnavailable = ExtractBits(cpuInfo[1], 7, 1);

    return (bool)topdownSlotsEventUnavailable;
}

/* Topdown backend bound unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX8_TopdownBackendBoundUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int topdownBackendBoundUnavailable = ExtractBits(cpuInfo[1], 8, 1);

    return (bool)topdownBackendBoundUnavailable;
}

/* Topdown bad speculation unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX9_TopdownBadSpeculationUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int topdownBadSpeculationUnavailable = ExtractBits(cpuInfo[1], 9, 1);

    return (bool)topdownBadSpeculationUnavailable;
}

/* Topdown frontend bound unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX10_TopdownFrontendBoundUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int topdownFrontendBoundUnavailable = ExtractBits(cpuInfo[1], 10, 1);

    return (bool)topdownFrontendBoundUnavailable;
}

/* Topdown retiring unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX11_TopdownRetiringUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int topdownRetiringUnavailable = ExtractBits(cpuInfo[1], 11, 1);

    return (bool)topdownRetiringUnavailable;
}

/* LBR inserts unavailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX12_LBRInsertsUnavailable()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int lbrInsertsUnavailable = ExtractBits(cpuInfo[1], 12, 1);

    return (bool)lbrInsertsUnavailable;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX13_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 13, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX14_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 14, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX15_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 15, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX16_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 16, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX17_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 17, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX18_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 18, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX19_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 19, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX20_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 20, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX21_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 21, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX22_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 22, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX23_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 23, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX24_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 24, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX25_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 25, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX26_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 26, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX27_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 27, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX28_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 28, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX29_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 29, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX30_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 30, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_EBX31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 31, 1);

    return (bool)reserved;
}

// ECX
/* Fixed counters bit mask. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000AECX0_31_FixedCountersBitMask()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    return cpuInfo[2];
}

// EDX
/* Number of fixed-function perf mon counters (if revision > 1). */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000AEDX0_4_NumberOfFixedFunctionPerfMonCounters()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int numberOfFixedFunctionPerfMonCounters = ExtractBits(cpuInfo[3], 0, 4);

    return numberOfFixedFunctionPerfMonCounters;
}

/* Bit width of fixed-function perf mon counters (if revision > 1). */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000AEDX5_12_BitWidthOfFixedFunctionPerfMonCounters()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int bitWidthOfFixedFunctionPerfMonCounters = ExtractBits(cpuInfo[3], 5, 8);

    return bitWidthOfFixedFunctionPerfMonCounters;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000AEDX13_14_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 13, 2);

    return reserved;
}

/* Any thread mode deprecation. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000AEDX15_AnyThreadModeDeprecation()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int anyThreadModeDeprecation = ExtractBits(cpuInfo[3], 15, 1);

    return anyThreadModeDeprecation;
}

/* Number of topdown microarchitecture analysis (TMA) slots per cycle. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000AEDX16_19_NumberOfTopdownMicroarchitectureAnalysisTMASlotsPerCycle()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int numberOfTopdownMicroarchitectureAnalysisTMASlotsPerCycle = ExtractBits(cpuInfo[3], 16, 4);

    return numberOfTopdownMicroarchitectureAnalysisTMASlotsPerCycle;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000AEDX20_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 20, 12);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x0000000B: Topology enumeration information, sub-leaf to query (0...n until EBX[15...0] = 0).

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000BEAX(int subLeafIndex)
{
    return GetCustom(0x0000000B, subLeafIndex, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000BEBX(int subLeafIndex)
{
    return GetCustom(0x0000000B, subLeafIndex, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000BECX(int subLeafIndex)
{
    return GetCustom(0x0000000B, subLeafIndex, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000BEDX(int subLeafIndex)
{
    return GetCustom(0x0000000B, subLeafIndex, 3);
}

// EAX
/* Number of bits that x2APIC ID must be shifted to right for next domain. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000BEAX0_4_NumberOfBitsThatX2APICIDMustBeShiftedToRightForNextDomain(int subLeafIndex)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000B, subLeafIndex);

    unsigned int numberOfBitsThatX2APICIDMustBeShiftedToRightForNextDomain = ExtractBits(cpuInfo[3], 0, 5);

    return numberOfBitsThatX2APICIDMustBeShiftedToRightForNextDomain;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000BEAX5_31_Reserved(int subLeafIndex)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000B, subLeafIndex);

    unsigned int reserved = ExtractBits(cpuInfo[3], 5, 27);

    return reserved;
}

// EBX
/* Number of logical processors across all the instances of this domain. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000BEBX0_15_NumberOfLogicalProcessors(int subLeafIndex)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000B, subLeafIndex);

    unsigned int numberOfLogicalProcessorsAcrossAllInstancesOfThisDomain = ExtractBits(cpuInfo[1], 0, 16);

    return numberOfLogicalProcessorsAcrossAllInstancesOfThisDomain;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000BEBX16_31_Reserved(int subLeafIndex)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000B, subLeafIndex);

    unsigned int reserved = ExtractBits(cpuInfo[1], 16, 16);

    return reserved;
}

// ECX
/* Input ECX sub-leaf index. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000BECX0_7_InputECXSubLeafIndex(int subLeafIndex)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000B, subLeafIndex);

    unsigned int inputECXSubLeafIndex = ExtractBits(cpuInfo[2], 0, 8);

    return inputECXSubLeafIndex;
}

/* Domain Type - (0=invalid, 1=thread, 2=core, implied=package/socket, 3-255=reserved). */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000BECX8_15_DomainType(int subLeafIndex)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000B, subLeafIndex);

    unsigned int domainType = ExtractBits(cpuInfo[2], 8, 8);

    return domainType;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000BECX16_31_Reserved(int subLeafIndex)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000B, subLeafIndex);

    unsigned int reserved = ExtractBits(cpuInfo[2], 16, 16);

    return reserved;
}

// EDX
/* x2APIC ID – always valid – does not vary with sub-leaf index. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000BEDX0_31_X2APICIDAlwaysValidDoesNotVaryWithSubLeafIndex(int subLeafIndex)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000B, subLeafIndex);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000000C: Reserved

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000CEAX()
{
    return GetCustom(0x0000000C, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000CEBX()
{
    return GetCustom(0x0000000C, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000CECX()
{
    return GetCustom(0x0000000C, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000CEDX()
{
    return GetCustom(0x0000000C, 0, 3);
}

#pragma endregion

#pragma region EAX=0x0000000D: XSAVE Features and State Components (ECX=0), (Sub 0) (main) (XCR0)

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000DEAX()
{
    return GetCustom(0x0000000D, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000DEBX()
{
    return GetCustom(0x0000000D, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000DECX()
{
    return GetCustom(0x0000000D, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000DEDX()
{
    return GetCustom(0x0000000D, 0, 3);
}

// EAX
/* Valid XCR0.31...0 bits. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000DEAX0_31_ValidXCR0Bits()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, 0);

    return cpuInfo[0];
}

// EBX
/* Current size (in bytes) of XSAVE/XRSTOR area (as per current XCR0). */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000DEBX0_31_CurrentSizeInBytesOfXSAVE_XRSTORAreaAsPerCurrentXCR0()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, 0);

    return cpuInfo[1];
}

// ECX
/* Max size (in bytes) of XSAVE/XRSTOR area (incl. XSAVE.HEADER) */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000DECX0_31_MaxSizeInBytesOfXSAVE_XRSTORAreaInclXSAVEHEADER()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, 0);

    return cpuInfo[2];
}

// EDX
/* Valid XCR0.63...32 bits. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000DEDX0_31_ValidXCR0Bits63_32Bits()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000000D: XSAVE Features and State Components (ECX=1), (Sub 1) (feat) (XSS)

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000DEAX_ECX1()
{
    return GetCustom(0x0000000D, 1, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000DEBX_ECX1()
{
    return GetCustom(0x0000000D, 1, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000DECX_ECX1()
{
    return GetCustom(0x0000000D, 1, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000DEDX_ECX1()
{
    return GetCustom(0x0000000D, 1, 3);
}

// EAX
/* XSAVEOPT. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000D_ECX1_EAX0_XSAVEOPT()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, 1);

    unsigned int xsaveopt = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)xsaveopt;
}

/* XSAVEC and compacted form of XRSTOR. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000D_ECX1_EAX1_XSAVECAndCompactedFormOfXRSTOR()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, 1);

    unsigned int xsavecAndCompactedFormOfXRSTOR = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)xsavecAndCompactedFormOfXRSTOR;
}

/* XGETBV with ECX=1. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000D_ECX1_EAX2_XGETBVWithECX1()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, 1);

    unsigned int xgetbvWithECX1 = ExtractBits(cpuInfo[0], 2, 1);

    return (bool)xgetbvWithECX1;
}

/* XSAVES/XRSTORS and XSS. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000D_ECX1_EAX3_XSAVES_XRSTORSAndXSS()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, 1);

    unsigned int xsavesXRSTORSAndXSS = ExtractBits(cpuInfo[0], 3, 1);

    return (bool)xsavesXRSTORSAndXSS;
}

/* XFD and XFD_ERR. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000D_ECX1_EAX4_XFDAndXFD_ERR()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, 1);

    unsigned int xfdAndXfd_ERR = ExtractBits(cpuInfo[0], 4, 1);

    return (bool)xfdAndXfd_ERR;
}

// Bits 5 - 31 are reserved
/* Reserved. */
//extern "C" __declspec(dllexport) int __cdecl GetEAX0000000D_ECX1_EAX5_Reserved()
//{
//    int cpuInfo[4];
//    __cpuidex(cpuInfo, 0x0000000D, 1);

//    unsigned int reserved = ExtractBits(cpuInfo[0], 5, 1);

//    return (bool)reserved;
//}

// EBX
/* Size (in bytes) in XSAVE area for XCR0 | XSS. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000D_ECX1_EBX0_31_SizeInBytesInXSAVEAreaForXCR0_XSS()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, 1);

    return cpuInfo[1];
}

// ECX
/* Valid XSS.31...0 bits. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000D_ECX1_ECX0_31_ValidXSSBits()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, 1);

    return cpuInfo[2];
}

// EDX
/* Valid XSS.63...32 bits. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000D_ECX1_EDX32_63_ValidXSSBits()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, 1);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000000D: XSAVE Features and State Components (ECX=2 to 62), (Sub n) (2 to 62) (comp)

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000DEAX_ECXN(int n)
{
    return GetCustom(0x0000000D, n, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000DEBX_ECXN(int n)
{
    return GetCustom(0x0000000D, n, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000DECX_ECXN(int n)
{
    return GetCustom(0x0000000D, n, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000DEDX_ECXN(int n)
{
    return GetCustom(0x0000000D, n, 3);
}

// EAX
/* Size (in bytes) in XSAVE/XRSTOR area for XCR0.n (n=ECX=2...62). */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000DEDX_ECXN_SizeInBytesInXSAVE_SRSTORAreaForXCR0N(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, n);

    return cpuInfo[0];
}

// EBX
/* Offset (in bytes) in XSAVE/XRSTOR area for XCR0.n (n=ECX=2...62). */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000DEDX_ECXN_OffsetInBytesInXSAVE_SRSTORAreaForXCR0N(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, n);

    return cpuInfo[1];
}

// ECX
/* 0 if component is valid in XCR0, 1 if component is valid in XSS. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000DEDX_ECXN_ECX0_ZeroIfComponentIsValidInXCR0_OneIfComponentIsValidInXSS(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, n);

    unsigned int zeroIfComponentIsValidInXCR0_OneIfComponentIsValidInXSS = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)zeroIfComponentIsValidInXCR0_OneIfComponentIsValidInXSS;
}

/* 0 if component immediately follows previous component, 1 if component is aligned to next 64 byte boundary. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000DEDX_ECXN_ECX1_ZeroIfComponentImmediatelyFollowsPreviousComponent_OneIfComponentIsAlignedToNext64ByteBoundary(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, n);

    unsigned int zeroIfComponentImmediatelyFollowsPreviousComponent_OneIfComponentIsAlignedToNext64ByteBoundary = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)zeroIfComponentImmediatelyFollowsPreviousComponent_OneIfComponentIsAlignedToNext64ByteBoundary;
}

/* XFD.n and XFD_ERR.n (n=ECX=2...62) are supported for component. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000A_ECXN_ECX2_XFDAndXFD_ERR(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000D, n);

    unsigned int xfdAndXfd_ERR = ExtractBits(cpuInfo[2], 2, 1);

    return (bool)xfdAndXfd_ERR;
}

// Bits 3 - 31 are reserved

// EDX
// Bits 0 - 31 are reserved

#pragma endregion

#pragma region EAX=0x0000000E: Reserved

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000EEAX()
{
    return GetCustom(0x0000000E, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000EEBX()
{
    return GetCustom(0x0000000E, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000EECX()
{
    return GetCustom(0x0000000E, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000EEDX()
{
    return GetCustom(0x0000000E, 0, 3);
}

#pragma endregion

#pragma region EAX=0x0000000F: RDT-M (QoS monitoring) enumeration, ECX=0 - resources: 0=main

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000FEAX()
{
    return GetCustom(0x0000000F, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000FEBX()
{
    return GetCustom(0x0000000F, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000FECX()
{
    return GetCustom(0x0000000F, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000FEDX()
{
    return GetCustom(0x0000000F, 0, 3);
}

// EAX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000FEAX_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, 0);

    return cpuInfo[0];
}

// EBX
/* Max range (zero-based) of RMID within this phys. processor of all types. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000FEBX_MaxRangeOfRMIDWithinThisPhysProcessorOfAllTypes()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, 0);

    return cpuInfo[1];
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000FECX_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, 0);

    return cpuInfo[2];
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000FEDX_0_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 0, 1);

    return reserved;
}

/* L3 cache QoS monitoring. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000FEDX_1_L3CacheQoSMonitoring()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, 0);

    unsigned int l3CacheQoSMonitoring = ExtractBits(cpuInfo[3], 1, 1);

    return l3CacheQoSMonitoring;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000FEDX_2_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 2, 30);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x0000000F: RDT-M (QoS monitoring) enumeration, ECX=1..n - 1=L3

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000FEAX_ECX(int n)
{
    return GetCustom(0x0000000F, n, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000FEBX_ECX(int n)
{
    return GetCustom(0x0000000F, n, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000FECX_ECX(int n)
{
    return GetCustom(0x0000000F, n, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000000FEDX_ECX(int n)
{
    return GetCustom(0x0000000F, n, 3);
}

// EAX
/* Counter width, offset from 24 bits (if 0, use FMS to pick the width). */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000F_ECX_EAX_0_7_CounterWidth(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, n);

    unsigned int counterWidth = ExtractBits(cpuInfo[0], 0, 8);

    return counterWidth;
}

/* Counter bit 61 is overflow bit. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000F_ECX_EAX_8_CounterBit61IsOverflowBit(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, n);

    unsigned int counterBit61IsOverflowBit = ExtractBits(cpuInfo[0], 8, 1);

    return (bool)counterBit61IsOverflowBit;
}

/* Non-CPU agent present, supporting Intel RDT CMT. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000F_ECX_EAX_9_NonCPUAgentPresentSupportingIntelRDTCMT(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, n);

    unsigned int nonCPUAgentPresent = ExtractBits(cpuInfo[0], 9, 1);

    return (bool)nonCPUAgentPresent;
}

/* Non-CPU agent present, supporting Intel RDT MBM. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000000F_ECX_EAX_10_NonCPUAgentPresentSupportingIntelRDTMBM(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, n);

    unsigned int nonCPUAgentPresent = ExtractBits(cpuInfo[0], 10, 1);

    return (bool)nonCPUAgentPresent;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000F_ECX_EAX_11_31_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, n);

    unsigned int reserved = ExtractBits(cpuInfo[0], 11, 21);

    return reserved;
}

// EBX
/* Conversion factor from QM_CTR value to occupancy metric (bytes). */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000F_ECX_EBX_0_31_ConversionFactorFromQM_CTRValueToOccupancyMetricBytes(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, n);

    return cpuInfo[1];
}

// ECX
/* Max. range (zero-based) of RMID within this resource type. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000F_ECX_ECX_0_31_MaxRangeOfRMIDWithinThisResourceType(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, n);

    return cpuInfo[2];
}

// EDX
/* L3 occupancy monitoring. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000F_ECX_EDX_0_L3OccupancyMonitoring(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, n);

    unsigned int l3OccupancyMonitoring = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)l3OccupancyMonitoring;
}

/* L3 total external bandwidth monitoring. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000F_ECX_EDX_1_L3TotalExternalBandwidthMonitoring(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, n);

    unsigned int l3TotalExternalBandwidthMonitoring = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)l3TotalExternalBandwidthMonitoring;
}

/* L3 local external bandwidth monitoring. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000F_ECX_EDX_2_L3LocalExternalBandwidthMonitoring(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, n);

    unsigned int l3LocalExternalBandwidthMonitoring = ExtractBits(cpuInfo[3], 2, 1);

    return (bool)l3LocalExternalBandwidthMonitoring;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000000F_ECX_EDX_3_31_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000000F, n);

    unsigned int reserved = ExtractBits(cpuInfo[3], 3, 29);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x00000010: RDT-A (QoS allocation) enumeration

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010EAX()
{
    return GetCustom(0x00000010, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010EBX()
{
    return GetCustom(0x00000010, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX()
{
    return GetCustom(0x00000010, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010EDX()
{
    return GetCustom(0x00000010, 0, 3);
}

// EAX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010EAX_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    return cpuInfo[0];
}

// EBX
/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010EBX0_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 0, 1);

    return (bool)reservedSupported;
}

/* L3 cache QoS enforcement. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010EBX1_L3CacheQoSEnforcementIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    unsigned int l3CacheQoSEnforcementSupported = ExtractBits(cpuInfo[1], 1, 1);

    return (bool)l3CacheQoSEnforcementSupported;
}

/* L2 cache QoS enforcement. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010EBX2_L2CacheQoSEnforcementIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    unsigned int l2CacheQoSEnforcementSupported = ExtractBits(cpuInfo[1], 2, 1);

    return (bool)l2CacheQoSEnforcementSupported;
}

/* MBA – Memory bandwidth allocation. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010EBX3_MBAMemoryBandwidthAllocationIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    unsigned int mBAMemoryBandwidthAllocatioSupported = ExtractBits(cpuInfo[1], 3, 1);

    return (bool)mBAMemoryBandwidthAllocatioSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010EBX4_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 4, 1);

    return (bool)reservedSupported;
}

/* CBA – Cache bandwidth allocation. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010EBX5_CBACacheBandwidthAllocationIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    unsigned int cBACacheBandwidthAllocationSupported = ExtractBits(cpuInfo[1], 5, 1);

    return (bool)cBACacheBandwidthAllocationSupported;
}

/* RP – resource priority. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010EBX6_RPResourcePriorityIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    unsigned int rpResourcePrioritySupported = ExtractBits(cpuInfo[1], 6, 1);

    return (bool)rpResourcePrioritySupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010EBX_7_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    unsigned int reserved = ExtractBits(cpuInfo[1], 7, 25);

    return reserved;
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    return cpuInfo[2];
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010EDX0_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)reservedSupported;
}

/* AMD APM: L3 cache allocation enforcement support (not confirmed by PPRs). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010EDX1_AMDAPMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    unsigned int amdAPMSupported = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)amdAPMSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010EDX_2_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000000);

    unsigned int reserved = ExtractBits(cpuInfo[3], 2, 30);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x00000010, ECX=0x00000001: RDT-A (QoS allocation) enumeration, (1 = L3)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX1EAX()
{
    return GetCustom(0x00000010, 0x00000001, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX1EBX()
{
    return GetCustom(0x00000010, 0x00000001, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX1ECX()
{
    return GetCustom(0x00000010, 0x00000001, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX1EDX()
{
    return GetCustom(0x00000010, 0x00000001, 3);
}

// EAX
/* Length of capacity bit mask for resource n using minus-one notation. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX1EAX_0_4_LengthOfCapacityBitMaskForResource()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000001);

    unsigned int lengthOfCapacityBitMaskForResource = ExtractBits(cpuInfo[0], 0, 5);

    return lengthOfCapacityBitMaskForResource;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX1EAX_5_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000001);

    unsigned int reserved = ExtractBits(cpuInfo[0], 5, 27);

    return reserved;
}

// EBX
/* Bit-granular map of isolation/contention of allocation units. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX1EBX_BitGranularMapOfIsolationContentionOfAllocationUnits()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000001);

    return cpuInfo[1];
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010ECX1ECX0_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000001);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)reservedSupported;
}

/* (ISE 049) was: updates of COS should be infrequent
 * (ISE 050) now: non-CPU agent present, supporting Intel RDT L3 CAT.
 */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010ECX1ECX1_ISE049_ISE050_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000001);

    unsigned int iSE049_ISE050Supported = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)iSE049_ISE050Supported;
}

/* Code/data prioritization – set L3_QOS_CFG MSR bit 0 to 1 to enable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010ECX1ECX2_CodeDataPrioritizationIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000001);

    unsigned int codeDataPrioritizationSupported = ExtractBits(cpuInfo[2], 2, 1);

    return (bool)codeDataPrioritizationSupported;
}

/* Non-contiguous capacity bitmasks. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010ECX1ECX3_NonContiguousCapacityBitmasksIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000001);

    unsigned int nonContiguousCapacityBitmasksSupported = ExtractBits(cpuInfo[2], 3, 1);

    return (bool)nonContiguousCapacityBitmasksSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX1ECX_4_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000001);

    unsigned int reserved = ExtractBits(cpuInfo[2], 4, 28);

    return reserved;
}

// EDX
/* Highest COS number supported for resource n. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX1EDX_0_15_HighestCOSNumberSupportedForResourceN()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000001);

    unsigned int highestCOSNumberSupportedForResourceN = ExtractBits(cpuInfo[3], 0, 16);

    return highestCOSNumberSupportedForResourceN;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX1EDX_16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000001);

    unsigned int reserved = ExtractBits(cpuInfo[3], 16, 16);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x00000010, ECX=0x00000002: RDT-A (QoS allocation) enumeration, (2 = L2)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX2EAX()
{
    return GetCustom(0x00000010, 0x00000002, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX2EBX()
{
    return GetCustom(0x00000010, 0x00000002, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX2ECX()
{
    return GetCustom(0x00000010, 0x00000002, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX2EDX()
{
    return GetCustom(0x00000010, 0x00000002, 3);
}

// EAX
/* Length of capacity bit mask for resource n using minus-one notation. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX2EAX_0_4_LengthOfCapacityBitMaskForResource()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000002);

    unsigned int lengthOfCapacityBitMaskForResource = ExtractBits(cpuInfo[0], 0, 5);

    return lengthOfCapacityBitMaskForResource;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX2EAX_5_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000002);

    unsigned int reserved = ExtractBits(cpuInfo[0], 5, 27);

    return reserved;
}

// EBX
/* Bit-granular map of isolation/contention of allocation units. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX2EBX_BitGranularMapOfIsolationContentionOfAllocationUnits()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000002);

    return cpuInfo[1];
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX2ECX_0_1_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000002);

    unsigned int reserved = ExtractBits(cpuInfo[2], 0, 2);

    return reserved;
}

/* Code/data prioritization – set L2_QOS_CFG MSR bit 0 to 1 to enable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010ECX2ECX2_CodeDataPrioritizationIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000002);

    unsigned int codeDataPrioritizationSupported = ExtractBits(cpuInfo[2], 2, 1);

    return (bool)codeDataPrioritizationSupported;
}

/* Non-contiguous capacity bitmasks. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010ECX2ECX3_NonContiguousCapacityBitmasksIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000002);

    unsigned int nonContiguousCapacityBitmasksSupported = ExtractBits(cpuInfo[2], 3, 1);

    return (bool)nonContiguousCapacityBitmasksSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX2ECX_4_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000002);

    unsigned int reserved = ExtractBits(cpuInfo[2], 4, 28);

    return reserved;
}

// EDX
/* Highest COS number supported for resource n. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX2EDX_0_15_HighestCOSNumberSupportedForResourceN()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000002);

    unsigned int highestCOSNumberSupportedForResourceN = ExtractBits(cpuInfo[3], 0, 16);

    return highestCOSNumberSupportedForResourceN;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX2EDX_16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000002);

    unsigned int reserved = ExtractBits(cpuInfo[3], 16, 16);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x00000010, ECX=0x00000003: RDT-A (QoS allocation) enumeration, (3 = MBA)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX3EAX()
{
    return GetCustom(0x00000010, 0x00000003, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX3EBX()
{
    return GetCustom(0x00000010, 0x00000003, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX3ECX()
{
    return GetCustom(0x00000010, 0x00000003, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX3EDX()
{
    return GetCustom(0x00000010, 0x00000003, 3);
}

// EAX
/* Maximum MBA throttling value for resource n using minus-one notation. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX3EAX_0_11_MaximumMBAThrottlingValueForResource()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000003);

    unsigned int maximumMBAThrottlingValueForResource = ExtractBits(cpuInfo[0], 0, 12);

    return maximumMBAThrottlingValueForResource;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX3EAX_12_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000003);

    unsigned int reserved = ExtractBits(cpuInfo[0], 12, 20);

    return reserved;
}

// EBX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX3EBX_0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000003);

    return cpuInfo[1];
}

// ECX
/* Per thread MBA controls. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010ECX3ECX0_PerThreadMBAControlsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000003);

    unsigned int perThreadMBAControls = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)perThreadMBAControls;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010ECX3ECX1_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000003);

    unsigned int reserved = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)reserved;
}

/* Response to delay value is linear. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010ECX3ECX2_ResponseToDelayValueIsLinearIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000003);

    unsigned int responseToDelayValueIsLinear = ExtractBits(cpuInfo[2], 2, 1);

    return (bool)responseToDelayValueIsLinear;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX3ECX_3_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000003);

    unsigned int reserved = ExtractBits(cpuInfo[2], 3, 29);

    return reserved;
}

// EDX
/* Highest COS number supported for resource n. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX3EDX_0_15_HighestCOSNumberSupportedForResourceN()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000003);

    unsigned int highestCOSNumberSupportedForResourceN = ExtractBits(cpuInfo[3], 0, 16);

    return highestCOSNumberSupportedForResourceN;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX3EDX_16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000003);

    unsigned int reserved = ExtractBits(cpuInfo[3], 16, 16);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x00000010, ECX=0x00000005: RDT-A (QoS allocation) enumeration, (5 = CBA)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX5EAX()
{
    return GetCustom(0x00000010, 0x00000005, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX5EBX()
{
    return GetCustom(0x00000010, 0x00000005, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX5ECX()
{
    return GetCustom(0x00000010, 0x00000005, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX5EDX()
{
    return GetCustom(0x00000010, 0x00000005, 3);
}

// EAX
/* Maximum CBA throttling value for resource n using minus-one notation. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX5EAX_0_7_MaximumCBAThrottlingValueForResource()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000005);

    unsigned int maximumCBAThrottlingValueForResource = ExtractBits(cpuInfo[0], 0, 8);

    return maximumCBAThrottlingValueForResource;
}

/* Scope of CBA QoS_Core_BW_Thrtl_n MSRs is logical processor. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX5EAX_8_11_ScopeOfCBAQoS_Core_BW_Thrtl_nMSRsIsLogicalProcessor()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000005);

    unsigned int scopeOfCBAQoS_Core_BW_Thrtl_nMSRsIsLogicalProcessor = ExtractBits(cpuInfo[0], 8, 4);

    return scopeOfCBAQoS_Core_BW_Thrtl_nMSRsIsLogicalProcessor;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX5EAX_12_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000005);

    unsigned int reserved = ExtractBits(cpuInfo[0], 12, 20);

    return reserved;
}

// EBX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX5EBX_0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000005);

    return cpuInfo[1];
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX5ECX_0_2_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000005);

    unsigned int reserved = ExtractBits(cpuInfo[0], 0, 3);

    return reserved;
}

/* Approximately linear response. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010ECX5ECX3_ApproximatelyLinearResponseIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000005);

    unsigned int approximatelyLinearResponse = ExtractBits(cpuInfo[2], 3, 1);

    return (bool)approximatelyLinearResponse;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX5ECX_4_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000005);

    unsigned int reserved = ExtractBits(cpuInfo[0], 4, 28);

    return reserved;
}

// EDX
/* Highest COS number supported for resource n. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX5EDX_0_15_HighestCOSNumberSupportedForResourceN()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000005);

    unsigned int highestCOSNumberSupportedForResourceN = ExtractBits(cpuInfo[3], 0, 16);

    return highestCOSNumberSupportedForResourceN;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX5EDX_16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000005);

    unsigned int reserved = ExtractBits(cpuInfo[3], 16, 16);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x00000010, ECX=0x00000006: RDT-A (QoS allocation) enumeration, (6 = RP)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX6EAX()
{
    return GetCustom(0x00000010, 0x00000006, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX6EBX()
{
    return GetCustom(0x00000010, 0x00000006, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX6ECX()
{
    return GetCustom(0x00000010, 0x00000006, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000010ECX6EDX()
{
    return GetCustom(0x00000010, 0x00000006, 3);
}

// EAX
/* Thread enable via RESOURCE_PRIORITY MSR. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010ECX6EAX0_ThreadEnableViaRESOURCE_PRIORITY_MSRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000006);

    unsigned int threadEnableViaRESOURCE_PRIORITY_MSR = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)threadEnableViaRESOURCE_PRIORITY_MSR;
}

/* Package enable via RESOURCE_PRIORITY_PKG MSR. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000010ECX6EAX1_PackageEnableViaRESOURCE_PRIORITY_PKG_MSRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000006);

    unsigned int packageEnableViaRESOURCE_PRIORITY_PKG_MSR = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)packageEnableViaRESOURCE_PRIORITY_PKG_MSR;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX6EAX_2_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000006);

    unsigned int reserved = ExtractBits(cpuInfo[3], 2, 30);

    return reserved;
}

// EBX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX6EBX_0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000006);

    return cpuInfo[1];
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX6ECX_0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000006);

    return cpuInfo[2];
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000010ECX6EDX_0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000010, 0x00000006);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x00000011: Reserved

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000011EAX()
{
    return GetCustom(0x00000011, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000011EBX()
{
    return GetCustom(0x00000011, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000011ECX()
{
    return GetCustom(0x00000011, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000011EDX()
{
    return GetCustom(0x00000011, 0, 3);
}

#pragma endregion

#pragma region EAX=0x00000012, ECX=0x00000000: SGX Capabilities (0=capabilities)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000012EAX()
{
    return GetCustom(0x00000012, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000012EBX()
{
    return GetCustom(0x00000012, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000012ECX()
{
    return GetCustom(0x00000012, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000012EDX()
{
    return GetCustom(0x00000012, 0, 3);
}

//EAX
/* SGX1 - ENCLS and ENCLU, #PF.SGX. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000012EAX0_SGX1IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int sgx1Supported = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)sgx1Supported;
}

/* SGX2 - EAUG/EMODPR/EMODT and EACCEPT/EMODPE/EACCEPTCOPY. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000012EAX1_SGX2IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int sgx2Supported = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)sgx2Supported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012EAX2_4_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 2, 3);

    return reserved;
}

/* ENCLV and EINCVIRTCHILD/EDECVIRTCHILD/ESETCONTEXT. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000012EAX5_ENCLV_And_EINCVIRTCHILD_EDECVIRTCHILD_ESETCONTEXTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int eNCLV_And_EINCVIRTCHILD_EDECVIRTCHILD_ESETCONTEXTSupported = ExtractBits(cpuInfo[0], 5, 1);

    return (bool)eNCLV_And_EINCVIRTCHILD_EDECVIRTCHILD_ESETCONTEXTSupported;
}

/* ETRACKC/ERDINFO/ELDBC/ELDUC. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000012EAX6_ETRACKC_ERDINFO_ELDBC_ELDUCIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int eTRACKC_ERDINFO_ELDBC_ELDUCSupported = ExtractBits(cpuInfo[0], 6, 1);

    return (bool)eTRACKC_ERDINFO_ELDBC_ELDUCSupported;
}

/* ENCLU[EVERIFYREPORT2]. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000012EAX7_ENCLU_EVERIFYREPORT2IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int eNCLU_EVERIFYREPORT2Supported = ExtractBits(cpuInfo[0], 7, 1);

    return (bool)eNCLU_EVERIFYREPORT2Supported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012EAX8_9_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 8, 2);

    return reserved;
}

/* ENCLS[EUPDATESVN]. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000012EAX10_ENCLS_EUPDATESVNIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int eNCLS_EUPDATESVNSupported = ExtractBits(cpuInfo[0], 10, 1);

    return (bool)eNCLS_EUPDATESVNSupported;
}

/* ENCLU[EDECCSSA]. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000012EAX11_ENCLU_EDECCSSAIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int eNCLU_EDECCSSASupported = ExtractBits(cpuInfo[0], 11, 1);

    return (bool)eNCLU_EDECCSSASupported;
}

/* ENCLU[EGETKEY256] and ENCLU[EREPORT2], and SGXLEPUBKEYHASH[4,5] and SGXLECONFIG MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000012EAX12_ENCLU_EGETKEY256_And_ENCLU_EREPORT2_And_SGXLEPUBKEYHASH_4_5_And_SGXLECONFIG_MSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int eNCLU_EGETKEY256_And_ENCLU_EREPORT2_And_SGXLEPUBKEYHASH_4_5_And_SGXLECONFIG_MSRsSupported = ExtractBits(cpuInfo[0], 12, 1);

    return (bool)eNCLU_EGETKEY256_And_ENCLU_EREPORT2_And_SGXLEPUBKEYHASH_4_5_And_SGXLECONFIG_MSRsSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012EAX13_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 13, 19);

    return reserved;
}

//EBX
/* Bit vector of supported extended features (that can be written to SSA.MISC). */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012EBX_0_31_BitVectorOfSupportedExtendedFeatures()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    return cpuInfo[1];
}

//ECX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECX_0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    return cpuInfo[2];
}

//EDX
/* Maximum enclave size in 2^n bytes when not in PM64. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012EDX0_7_MaximumEnclaveSizeIn2ToTheNBytesWhenNotInPM64()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int maximumEnclaveSizeIn2ToTheNBytesWhenNotInPM64 = ExtractBits(cpuInfo[3], 0, 8);

    return maximumEnclaveSizeIn2ToTheNBytesWhenNotInPM64;
}

/* Maximum enclave size in 2^n bytes when in PM64. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012EDX8_15_MaximumEnclaveSizeIn2ToTheNBytesWhenInPM64()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int maximumEnclaveSizeIn2ToTheNBytesWhenInPM64 = ExtractBits(cpuInfo[3], 8, 8);

    return maximumEnclaveSizeIn2ToTheNBytesWhenInPM64;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012EDX16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 16, 16);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x00000012, ECX=0x00000001: SGX Capabilities (1=SECS)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000012ECX1EAX()
{
    return GetCustom(0x00000012, 1, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000012ECX1EBX()
{
    return GetCustom(0x00000012, 1, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000012ECX1ECX()
{
    return GetCustom(0x00000012, 1, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000012ECX1EDX()
{
    return GetCustom(0x00000012, 1, 3);
}

//EAX
/* SECS.ATTRIBUTES.31...0 that can be set with ENCLS[ECREATE]. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECX1_EAX_0_31_SECS_ATTRIBUTES_31_0_ThatCanBeSetWithENCLS_ECREATE()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 1);

    return cpuInfo[0];
}

//EBX
/* SECS.ATTRIBUTES.63...32 that can be set with ENCLS[ECREATE]. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECX1_EBX_0_31_SECS_ATTRIBUTES_63_32_ThatCanBeSetWithENCLS_ECREATE()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 1);

    return cpuInfo[1];
}

//ECX
/* SECS.ATTRIBUTES.95...64 that can be set with ENCLS[ECREATE]. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECX1_ECX_0_31_SECS_ATTRIBUTES_95_64_ThatCanBeSetWithENCLS_ECREATE()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 1);

    return cpuInfo[2];
}

//EDX
/* SECS.ATTRIBUTES.127...96 that can be set with ENCLS[ECREATE]. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECX1_EDX_0_31_SECS_ATTRIBUTES_127_96_ThatCanBeSetWithENCLS_ECREATE()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, 1);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x00000012, ECX=0x00000002 to n: SGX Capabilities (2...n=EPC)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000012ECXNEAX(int n)
{
    return GetCustom(0x00000012, n, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000012ECXNEBX(int n)
{
    return GetCustom(0x00000012, n, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000012ECXNECX(int n)
{
    return GetCustom(0x00000012, n, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000012ECXNEDX(int n)
{
    return GetCustom(0x00000012, n, 3);
}

//EAX
/* 0000b = not valid, 0001b = leaf is valid, other = reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECXN_EAX0_3_LeafValid_NotValid_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, n);

    unsigned int leafValid_NotValid_Reserved = ExtractBits(cpuInfo[0], 0, 4);

    return leafValid_NotValid_Reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECXN_EAX4_11_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, n);

    unsigned int reserved = ExtractBits(cpuInfo[0], 4, 8);

    return reserved;
}

/* EPC base bits 31...12. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECXN_EAX12_31_EPCBaseBits_31_12(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, n);

    unsigned int ePCBaseBits_31_12 = ExtractBits(cpuInfo[0], 12, 20);

    return ePCBaseBits_31_12;
}

//EBX
/* EPC base bits 51...32. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECXN_EBX0_19_EPCBaseBits_51_32(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, n);

    unsigned int ePCBaseBits_51_32 = ExtractBits(cpuInfo[1], 0, 20);

    return ePCBaseBits_51_32;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECXN_EBX20_31_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, n);

    unsigned int reserved = ExtractBits(cpuInfo[1], 20, 12);

    return reserved;
}

//ECX
/* EPC section protection
 * 0000b = not valid
 * 0001b = confidentiality + integrity + replay
 * 0010b = confidentiality
 * 0011b = confidentiality + integrity
 * other = reserved.
 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECXN_ECX0_3_EPCSectionProtection(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, n);

    unsigned int ePCSectionProtection = ExtractBits(cpuInfo[2], 0, 4);

    return ePCSectionProtection;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECXN_ECX4_11_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, n);

    unsigned int reserved = ExtractBits(cpuInfo[2], 4, 8);

    return reserved;
}

/* EPC size bits 31...12. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECXN_ECX12_31_EPCSizeBits_31_12(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, n);

    unsigned int epcSizeBits_31_12 = ExtractBits(cpuInfo[2], 12, 20);

    return epcSizeBits_31_12;
}

//EDX
/* EPC size bits 51...32. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECXN_EDX0_19_EPCSizeBits_51_32(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, n);

    unsigned int epcSizeBits_51_32 = ExtractBits(cpuInfo[3], 0, 20);

    return epcSizeBits_51_32;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000012ECXN_EDX20_31_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000012, n);

    unsigned int reserved = ExtractBits(cpuInfo[3], 20, 12);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x00000013: Reserved

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000013EAX()
{
    return GetCustom(0x00000013, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000013EBX()
{
    return GetCustom(0x00000013, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000013ECX()
{
    return GetCustom(0x00000013, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000013EDX()
{
    return GetCustom(0x00000013, 0, 3);
}

#pragma endregion

#pragma region EAX=0x00000014, ECX=0x00000000: Processor Trace feature bits in EBX and ECX

extern "C" __declspec(dllexport) char* __cdecl GetEAX14ECX0EAX()
{
    return GetCustom(0x00000014, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX14ECX0EBX()
{
    return GetCustom(0x00000014, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX14ECX0ECX()
{
    return GetCustom(0x00000014, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX14ECX0EDX()
{
    return GetCustom(0x00000014, 0, 3);
}

// EAX
/* Max sub-leaf. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000014EAX_0_31_MaxSubleaf()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000014, 0);

    return cpuInfo[0];
}

// EBX Feature Bits
/* CR3 filtering supported - (cr3_filter). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX0_Cr3FilterIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int cr3FilterSupported = ExtractBits(cpuInfo[1], 0, 1);

    return (bool)cr3FilterSupported;
}

/* Configurable PSB (Packet Stream Boundary) packet rate and Cycle-Accurate Mode (CYC packets) supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX1_ConfigurablePSBIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int configurablePSBSupported = ExtractBits(cpuInfo[1], 1, 1);

    return (bool)configurablePSBSupported;
}

/* IP filtering, TraceStop filtering and preservation of PT MSRs across warm reset supported - (ip_filter). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX2_IPFilterIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int ipFilterSupported = ExtractBits(cpuInfo[1], 2, 1);

    return (bool)ipFilterSupported;
}

/* MTC (Mini Time Counter) timing packets supported, and suppression of COFI (Change of Flow Instructions) packets supported. - (mtc). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX3_MtcIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int mtcSupported = ExtractBits(cpuInfo[1], 3, 1);

    return (bool)mtcSupported;
}

/* PTWRITE instruction supported - (ptwrite). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX4_PtwriteIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int ptwriteSupported = ExtractBits(cpuInfo[1], 4, 1);

    return (bool)ptwriteSupported;
}

/* Power Event Trace supported - (pwr_evt_­trace). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX5_PwrEvtTraceIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int pwrEvtTraceSupported = ExtractBits(cpuInfo[1], 5, 1);

    return (bool)pwrEvtTraceSupported;
}

/* Preservation of PSB and PMI (performance monitoring interrupt) supported - (pmi_preserve). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX6_PmiPreserveIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int pmiPreserveSupported = ExtractBits(cpuInfo[1], 6, 1);

    return (bool)pmiPreserveSupported;
}

/* Event Trace packet generation supported (event_trace). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX7_EventTraceIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int eventTraceSupported = ExtractBits(cpuInfo[1], 7, 1);

    return (bool)eventTraceSupported;
}

/* TNT (Branch Taken-Not-Taken) packet generation disable supported. - (tnt_dis). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX8_TntDisIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int tntDisSupported = ExtractBits(cpuInfo[1], 8, 1);

    return (bool)tntDisSupported;
}

/* PTTT (Processor Trace Trigger Tracing) supported - (PTTT). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX9_PtttIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int ptttSupported = ExtractBits(cpuInfo[1], 9, 1);

    return (bool)ptttSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX10_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 10, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX11_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 11, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX12_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 12, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX13_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 13, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX14_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 14, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX15_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 15, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 16, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX17_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 17, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX18_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 18, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX19_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 19, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX20_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 20, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX21_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 21, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX22_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 22, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX23_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 23, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 24, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 25, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 26, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 27, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 28, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 29, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 30, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_EBX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 31, 1);

    return (bool)reservedSupported;
}

// ECX Feature Bits
/* ToPA (Table of Physical Addresses) output mechanism for trace packets supported - (topaout). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX0_TopaOutIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int topaOutSupported = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)topaOutSupported;
}

/* ToPA tables can contain hold multiple output entries - (mentry). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX1_MentryIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int mentrySupported = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)mentrySupported;
}

/* Single-Range Output scheme supported - (sngl_rng_out). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX2_SnglRngOutIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int snglRngOutSupported = ExtractBits(cpuInfo[2], 2, 1);

    return (bool)snglRngOutSupported;
}

/* Output to Trace Transport subsystem supported - (trace_transport_subsystem). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX3_TraceTransportSubsystemIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int traceTransportSubsystemSupported = ExtractBits(cpuInfo[2], 3, 1);

    return (bool)traceTransportSubsystemSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX4_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 4, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX5_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 5, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX6_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 6, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX7_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 7, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX8_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 8, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX9_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 9, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX10_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 10, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX11_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 11, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX12_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 12, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX13_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 13, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX14_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 14, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX15_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 15, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 16, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX17_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 17, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX18_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 18, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX19_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 19, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX20_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 20, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX21_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 21, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX22_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 22, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX23_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 23, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 24, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 25, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 26, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 27, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 28, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 29, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 30, 1);

    return (bool)reservedSupported;
}

/* IP (Instruction Pointer) format for trace packets that contain IP payloads / IP payloads are LIP. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX0_ECX31_IPFormatForTracePacketsThatContainIPPayloadsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, 0);

    unsigned int iPFormatForTracePacketsThatContainIPPayloadsSupported = ExtractBits(cpuInfo[2], 31, 1);

    return (bool)iPFormatForTracePacketsThatContainIPPayloadsSupported;
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000014EDX_0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000014, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x00000014, ECX=0x00000001 to N: Processor Trace packet generation information in EAX, EBX and ECX - Details

extern "C" __declspec(dllexport) char* __cdecl GetEAX14ECX1EAX(int n)
{
    return GetCustom(0x00000014, n, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX14ECX1EBX(int n)
{
    return GetCustom(0x00000014, n, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX14ECX1ECX(int n)
{
    return GetCustom(0x00000014, n, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX14ECX1EDX(int n)
{
    return GetCustom(0x00000014, n, 3);
}

// EAX
/* Number of configurable address ranges for filtering = (rangecnt). */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1EAX0_2_Rangecnt(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int rangecnt = ExtractBits(cpuInfo[0], 0, 2);

    return rangecnt;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1EAX3_7_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int reserved = ExtractBits(cpuInfo[0], 3, 5);

    return reserved;
}

/* Number of IA32_RTIT_TRIGGERx_CFG MSRs. (Number of triggers supported is 4x this value) - (TRIGGER_CFG_CNT). */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1EAX8_10_TriggerConfigCount(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int triggerConfigCount = ExtractBits(cpuInfo[0], 8, 3);

    return triggerConfigCount;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1EAX11_14_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int reserved = ExtractBits(cpuInfo[0], 11, 4);

    return reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1EAX15_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int reserved = ExtractBits(cpuInfo[0], 15, 1);

    return reserved;
}

/* Bitmap of supported MTC period encodings - (mtc_rate). */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1EAX16_31_MtcRate(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int mtcRate = ExtractBits(cpuInfo[0], 16, 16);

    return mtcRate;
}

// EBX
/* Bitmap of supported cycle threshold value encodings - (cyc_thresholds). */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1EBX0_15_CycThresholds(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int cycThresholds = ExtractBits(cpuInfo[1], 0, 16);

    return cycThresholds;
}

/* Bitmap of supported Configurable PSB frequency encodings - (psb_rate). */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1EBX16_31_PsbRate(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int psbRate = ExtractBits(cpuInfo[1], 16, 16);

    return psbRate;
}

// ECX
/* Trigger Action EN_ICNT supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX1ECX0_Icnt(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int icnt = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)icnt;
}

/* Trigger actions TRACE_PAUSE and TRACE_RESUME supported = (TRIGGER_PAUSE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX1ECX1_TriggerPause(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int triggerPause = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)triggerPause;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1ECX2_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int reserved = ExtractBits(cpuInfo[2], 2, 1);

    return reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1ECX3_7_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int reserved = ExtractBits(cpuInfo[2], 3, 5);

    return reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1ECX8_10_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int reserved = ExtractBits(cpuInfo[2], 8, 3);

    return reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1ECX11_14_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int reserved = ExtractBits(cpuInfo[2], 11, 4);

    return reserved;
}

/* Trigger input DR match supported - (TRIGGER_­DR_MATCH). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX14ECX1ECX15_TriggerDrMatch(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int triggerDrMatch = ExtractBits(cpuInfo[2], 15, 1);

    return (bool)triggerDrMatch;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX14ECX1ECX16_31_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x14, n);
    unsigned int reserved = ExtractBits(cpuInfo[2], 16, 16);

    return reserved;
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000014_ECX1_EDX_0_31_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000014, n);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x00000015: TSC and Core Crystal frequency information

extern "C" __declspec(dllexport) char* __cdecl GetEAX15EAX()
{
    return GetCustom(0x00000015, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX15EBX()
{
    return GetCustom(0x00000015, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX15ECX()
{
    return GetCustom(0x00000015, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX15EDX()
{
    return GetCustom(0x00000015, 0, 3);
}

/* Ratio of TSC frequency to Core Crystal Clock frequency, denominator */
extern "C" __declspec(dllexport) int __cdecl GetEAX15EAX_RatioOfTSCFrequencyToCoreCrystalClockFrequency_Denominator()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x15, 0);

    return cpuInfo[0];
}

/* Ratio of TSC frequency to Core Crystal Clock frequency, numerator */
extern "C" __declspec(dllexport) int __cdecl GetEAX15EBX_RatioOfTSCFrequencyToCoreCrystalClockFrequency_Numerator()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x15, 0);

    return cpuInfo[1];
}

/* Core Crystal Clock frequency, in units of Hz */
extern "C" __declspec(dllexport) int __cdecl GetEAX15ECX_CoreCrystalClockFrequencyInHz()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x15, 0);

    return cpuInfo[2];
}

/*
extern "C" __declspec(dllexport) int __cdecl GetEAX15EDX_TSCFrequencyInUnitsOfHz()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x15, 0);

    return cpuInfo[3];
}
*/

/* Reserved */
extern "C" __declspec(dllexport) int __cdecl GetEAX15EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x15, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x00000016: Processor and Bus specification frequencies

extern "C" __declspec(dllexport) char* __cdecl GetEAX16EAX()
{
    return GetCustom(0x00000016, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX16EBX()
{
    return GetCustom(0x00000016, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX16ECX()
{
    return GetCustom(0x00000016, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX16EDX()
{
    return GetCustom(0x00000016, 0, 3);
}

/* Processor Base Frequency (in MHz) */
extern "C" __declspec(dllexport) int __cdecl GetEAX16EAX0_15_ProcessorBaseFrequencyInMHz()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x16, 0);
    unsigned int processorBaseFrequency = ExtractBits(cpuInfo[0], 0, 16);

    return processorBaseFrequency;
}

/* Reserved */
extern "C" __declspec(dllexport) int __cdecl GetEAX16EAX16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x16, 0);
    unsigned int reserved = ExtractBits(cpuInfo[0], 16, 16);

    return reserved;
}

/* Processor Maximum Frequency (in MHz)*/
extern "C" __declspec(dllexport) int __cdecl GetEAX16EBX0_15_ProcessorMaxFrequencyInMHz()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x16, 0);
    unsigned int processorMaxFrequency = ExtractBits(cpuInfo[1], 0, 16);

    return processorMaxFrequency;
}

/* Reserved */
extern "C" __declspec(dllexport) int __cdecl GetEAX16EBX16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x16, 0);
    unsigned int reserved = ExtractBits(cpuInfo[1], 16, 16);

    return reserved;
}

/* Bus/Reference frequency (in MHz) */
extern "C" __declspec(dllexport) int __cdecl GetEAX16ECX0_15_BusReferenceFrequencyInMHz()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x16, 0);
    unsigned int busReferenceFrequency = ExtractBits(cpuInfo[2], 0, 16);

    return busReferenceFrequency;
}

/* Reserved */
extern "C" __declspec(dllexport) int __cdecl GetEAX16ECX16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x16, 0);
    unsigned int reserved = ExtractBits(cpuInfo[2], 16, 16);

    return reserved;
}

/* Reserved */
extern "C" __declspec(dllexport) int __cdecl GetEAX16EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x16, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x00000017: SoC Vendor Attribute Enumeration - ECX=0x0 = (main)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017EAX()
{
    return GetCustom(0x00000017, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017EBX()
{
    return GetCustom(0x00000017, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX()
{
    return GetCustom(0x00000017, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017EDX()
{
    return GetCustom(0x00000017, 0, 3);
}

/* Max sub-leaf */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017EAX0_31_MaxSubleaf()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 0);

    return cpuInfo[0];
}

/* Vendor ID (1=Spreadtrum) */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017EBX0_15_VendorId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 0);
    unsigned int vendorId = ExtractBits(cpuInfo[1], 0, 16);

    return vendorId;
}

/* Vendor ID uses industry standard enumeration scheme (0=no, 1=yes). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000017EBX16_VendorIDUsesIndustryStandardEnumerationScheme()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 0);

    unsigned int vendorIDUsesIndustryStandardEnumerationScheme = ExtractBits(cpuInfo[1], 16, 1);

    return (bool)vendorIDUsesIndustryStandardEnumerationScheme;
}

/* Reserved */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017EBX17_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 0);
    unsigned int reserved = ExtractBits(cpuInfo[1], 17, 15);

    return reserved;
}

/* Project ID */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX0_31_ProjectId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 0);

    return cpuInfo[2];
}

/* Stepping ID */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017EDX0_31_SteppingId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x00000017: SoC Vendor Attribute Enumeration - ECX=0x1 = (output 1 of 3)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX1EAX()
{
    return GetCustom(0x00000017, 1, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX1EBX()
{
    return GetCustom(0x00000017, 1, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX1ECX()
{
    return GetCustom(0x00000017, 1, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX1EDX()
{
    return GetCustom(0x00000017, 1, 3);
}

/* UTF-8 encoded vendor brand string – part 1/12 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX1EAX0_31_UTF8EncodedVendorBrandStringPart1()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 1);

    return cpuInfo[0];
}

/* UTF-8 encoded vendor brand string – part 2/12 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX1EBX0_31_UTF8EncodedVendorBrandStringPart2()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 1);

    return cpuInfo[1];
}

/* UTF-8 encoded vendor brand string – part 3/12 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX1ECX0_31_UTF8EncodedVendorBrandStringPart3()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 1);

    return cpuInfo[2];
}

/* UTF-8 encoded vendor brand string – part 4/12 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX1EDX0_31_UTF8EncodedVendorBrandStringPart4()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 1);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x00000017: SoC Vendor Attribute Enumeration - ECX=0x2 = (output 2 of 3)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX2EAX()
{
    return GetCustom(0x00000017, 2, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX2EBX()
{
    return GetCustom(0x00000017, 2, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX2ECX()
{
    return GetCustom(0x00000017, 2, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX2EDX()
{
    return GetCustom(0x00000017, 2, 3);
}

/* UTF-8 encoded vendor brand string – part 5/12 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX2EAX0_31_UTF8EncodedVendorBrandStringPart5()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 2);

    return cpuInfo[0];
}

/* UTF-8 encoded vendor brand string – part 6/12 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX2EBX0_31_UTF8EncodedVendorBrandStringPart6()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 2);

    return cpuInfo[1];
}

/* UTF-8 encoded vendor brand string – part 7/12 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX2ECX0_31_UTF8EncodedVendorBrandStringPart7()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 2);

    return cpuInfo[2];
}

/* UTF-8 encoded vendor brand string – part 8/12 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX2EDX0_31_UTF8EncodedVendorBrandStringPart8()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 2);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x00000017: SoC Vendor Attribute Enumeration - ECX=0x3 = (output 3 of 3)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX3EAX()
{
    return GetCustom(0x00000017, 3, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX3EBX()
{
    return GetCustom(0x00000017, 3, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX3ECX()
{
    return GetCustom(0x00000017, 3, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000017ECX3EDX()
{
    return GetCustom(0x00000017, 3, 3);
}

/* UTF-8 encoded vendor brand string – part 9/12 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX3EAX0_31_UTF8EncodedVendorBrandStringPart9()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 3);

    return cpuInfo[0];
}

/* UTF-8 encoded vendor brand string – part 10/12 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX3EBX0_31_UTF8EncodedVendorBrandStringPart10()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 3);

    return cpuInfo[1];
}

/* UTF-8 encoded vendor brand string – part 11/12 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX3ECX0_31_UTF8EncodedVendorBrandStringPart11()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 3);

    return cpuInfo[2];
}

/* UTF-8 encoded vendor brand string – part 12/12 */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000017ECX3EDX0_31_UTF8EncodedVendorBrandStringPart12()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000017, 3);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x00000018: TLB Hierarchy and Topology

extern "C" __declspec(dllexport) char* __cdecl GetEAX18EAX()
{
    return GetCustom(0x00000018, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX18EBX()
{
    return GetCustom(0x00000018, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX18ECX()
{
    return GetCustom(0x00000018, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX18EDX()
{
    return GetCustom(0x00000018, 0, 3);
}

#pragma endregion

#pragma region EAX=0x00000019: Intel Key Locker Features

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000019EAX()
{
    return GetCustom(0x00000019, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000019EBX()
{
    return GetCustom(0x00000019, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000019ECX()
{
    return GetCustom(0x00000019, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000019EDX()
{
    return GetCustom(0x00000019, 0, 3);
}

/* CPL0 - KL restricted to CPL0. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000019_EAX0_CPL0()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);

    unsigned int cpl0Supported = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)cpl0Supported;
}

/* NO_ENC - KL restricted to no-encrypt. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000019_EAX1_NO_ENC()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);

    unsigned int noEncSupported = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)noEncSupported;
}

/* NO_DEC - KL restricted to no-decrypt. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000019_EAX2_NO_DEC()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);

    unsigned int noDecSupported = ExtractBits(cpuInfo[0], 2, 1);

    return (bool)noDecSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000019EAX3_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);
    unsigned int reserved = ExtractBits(cpuInfo[0], 3, 28);

    return reserved;
}

/* AES_KL_E - AES KL enabled (CR4.KL=1) – note: a SKU may force 0 when in SMM. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000019_EBX0_AES_KL_E()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);

    unsigned int aesKlEnabled = ExtractBits(cpuInfo[1], 0, 1);

    return (bool)aesKlEnabled;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000019_EBX1_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 1, 1);

    return (bool)reserved;
}

/* AES_WIDE - AES KL wide instructions supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000019_EBX2_AES_WIDE()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);

    unsigned int aesWideSupported = ExtractBits(cpuInfo[1], 2, 1);

    return (bool)aesWideSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000019_EBX3_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 3, 1);

    return (bool)reserved;
}

/* IWKEYBACKUP -  	internal wrapping key backup supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000019_EBX4_IWKEYBACKUP()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);

    unsigned int iWKEYBACKUP = ExtractBits(cpuInfo[1], 4, 1);

    return (bool)iWKEYBACKUP;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000019EBX5_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);
    unsigned int reserved = ExtractBits(cpuInfo[1], 5, 26);

    return reserved;
}

/* NO_BACKUP - LOADIWKEY supports NoBackup parameter. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000019_ECX0_NO_BACKUP()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);

    unsigned int noBackupSupported = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)noBackupSupported;
}

/* RAND_IW_KEY - supports KeySource=1, i.e. randomization of the internal wrapping key. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000019_ECX1_RAND_IW_KEY()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);

    unsigned int randIwKeySupported = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)randIwKeySupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000019ECX2_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);
    unsigned int reserved = ExtractBits(cpuInfo[2], 2, 29);

    return reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000019EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000019, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000001A: Core Model Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001AEAX()
{
    return GetCustom(0x0000001A, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001AEBX()
{
    return GetCustom(0x0000001A, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001AECX()
{
    return GetCustom(0x0000001A, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001AEDX()
{
    return GetCustom(0x0000001A, 0, 3);
}

/* Core native model ID
 * Atom 0=TNT, 1=GRM, 2=CRM, 3=SKM, 4=DKM, 5=ARW
 * Core 0=SNC, 1=GLC, 2=RWC, 3=LNC, 4=CGC, 5=CYC.
 */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001AEAX0_23_CoreNativeModelId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001A, 0);
    unsigned int coreNativeModelId = ExtractBits(cpuInfo[0], 0, 24);

    return coreNativeModelId;
}

/* Core type (10h=reserved, 20h=Atom, 30h=reserved, 40h=Core) */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001AEAX24_31_CoreType()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001A, 0);
    unsigned int coreType = ExtractBits(cpuInfo[0], 24, 8);

    return coreType;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001AEBX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001A, 0);

    return cpuInfo[1];
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001AECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001A, 0);

    return cpuInfo[2];
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001AEDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001A, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000001B: PCONFIG Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001BEAX()
{
    return GetCustom(0x0000001B, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001BEBX()
{
    return GetCustom(0x0000001B, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001BECX()
{
    return GetCustom(0x0000001B, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001BEDX()
{
    return GetCustom(0x0000001B, 0, 3);
}

/* Sub-leaf (0) – invalid */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001BEAX0_11_Subleaf0Invalid()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001B, 0);
    unsigned int subleaf0Invalid = ExtractBits(cpuInfo[0], 0, 12);

    return subleaf0Invalid;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001BEAX12_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001B, 0);
    unsigned int reserved = ExtractBits(cpuInfo[0], 12, 20);

    return reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001BEBX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001B, 0);

    return cpuInfo[1];
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001BECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001B, 0);

    return cpuInfo[2];
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001BEDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001B, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000001B: ECX=0x1, 1=target ID - PCONFIG Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001BECX1EAX()
{
    return GetCustom(0x0000001B, 1, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001BECX1EBX()
{
    return GetCustom(0x0000001B, 1, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001BECX1ECX()
{
    return GetCustom(0x0000001B, 1, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001BECX1EDX()
{
    return GetCustom(0x0000001B, 1, 3);
}

/* Sub-leaf (1) – target ID */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001BECX1EAX0_11_Subleaf1TargetId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001B, 1);
    unsigned int subleaf1TargetId = ExtractBits(cpuInfo[0], 0, 12);

    return subleaf1TargetId;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001BECX1EAX12_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001B, 1);
    unsigned int reserved = ExtractBits(cpuInfo[0], 12, 20);

    return reserved;
}

/* Target ID 1 – (0=invalid, 1=MK-TME, 2=TSE, 3...n=reserved). */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001BECX1EBX0_31_TargetId1()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001B, 1);

    return cpuInfo[1];
}

/* Target ID 2 – (0=invalid, 1=MK-TME, 2=TSE, 3...n=reserved). */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001BECX1ECX0_31_TargetId2()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001B, 1);

    return cpuInfo[2];
}

/* Target ID 3 – (0=invalid, 1=MK-TME, 2=TSE, 3...n=reserved). */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001BECX1EDX0_31_TargetId3()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001B, 1);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000001C: LBR Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001CEAX()
{
    return GetCustom(0x0000001C, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001CEBX()
{
    return GetCustom(0x0000001C, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001CECX()
{
    return GetCustom(0x0000001C, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001CEDX()
{
    return GetCustom(0x0000001C, 0, 3);
}

/* For each bit n = 1, LBR_DEPTH.DEPTH value 8*(n+1) is supported. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001CEAX0_7_LBR_DEPTH()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);
    unsigned int lbrDepth = ExtractBits(cpuInfo[0], 0, 8);

    return lbrDepth;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001CEAX8_29_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);
    unsigned int reserved = ExtractBits(cpuInfo[0], 8, 22);

    return reserved;
}

/* LBR cleared on MWAIT > C1. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000001C_EAX30_LBRClearedOnMWAITGreaterThanC1()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);

    unsigned int lbrClearedOnMWAITGreaterThanC1 = ExtractBits(cpuInfo[0], 30, 1);

    return (bool)lbrClearedOnMWAITGreaterThanC1;
}

/* LBR IP value type (0=EIP, 1=LIP) – note: LIP=EIP if flat memory model. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001CEAX31_LBRIPValueType()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);
    unsigned int lbrIPValueType = ExtractBits(cpuInfo[0], 31, 1);

    return lbrIPValueType;
}

/* LBR_CTL[2...1] for CPL filtering. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000001C_EBX0_LBRCTLForCPLFiltering()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);

    unsigned int lbrCTLForCPLFiltering = ExtractBits(cpuInfo[1], 0, 1);

    return (bool)lbrCTLForCPLFiltering;
}

/* LBR_CTL[22...16] for branch filtering. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000001C_EBX1_LBRCTLForBranchFiltering()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);

    unsigned int lbrCTLForBranchFiltering = ExtractBits(cpuInfo[1], 1, 1);

    return (bool)lbrCTLForBranchFiltering;
}

/* LBR_CTL[3] for call stack mode. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000001C_EBX2_LBRCTLForCallStackMode()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);

    unsigned int lbrCTLForCallStackMode = ExtractBits(cpuInfo[1], 2, 1);

    return (bool)lbrCTLForCallStackMode;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001CEBX3_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);
    unsigned int reserved = ExtractBits(cpuInfo[1], 3, 28);

    return reserved;
}

/* LBR_x_INFO[63] indicates branch misprediction. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000001C_ECX0_LBRxINFOIndicatesBranchMisprediction()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);

    unsigned int lbrxINFOIndicatesBranchMisprediction = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)lbrxINFOIndicatesBranchMisprediction;
}

/* LBR_x_INFO[15...0] indicates cycles since last LBR entry
 * LBR_x_INFO[60] indicates whether cycle count is valid.
 */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000001C_ECX1_LBRxINFOIndicatesCycles()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);

    unsigned int lbrxINFOIndicatesCycles = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)lbrxINFOIndicatesCycles;
}

/* LBR_x_INFO[59...56] indicates branch type. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX0000001C_ECX2_LBRxINFOIndicatesBranchType()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);

    unsigned int lbrxINFOIndicatesBranchType = ExtractBits(cpuInfo[2], 2, 1);

    return (bool)lbrxINFOIndicatesBranchType;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001CECX3_15_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);
    unsigned int reserved = ExtractBits(cpuInfo[2], 3, 13);

    return reserved;
}

/* Event logging bitmap – bit per perf mon counter with LBR event logging. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001CECX16_19_EventLoggingBitmap()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);
    unsigned int eventLoggingBitmap = ExtractBits(cpuInfo[2], 16, 4);

    return eventLoggingBitmap;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001CECX20_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);
    unsigned int reserved = ExtractBits(cpuInfo[2], 20, 12);

    return reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX0000001CEDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001C, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000001D: Intel AMX Tile Information - (main)

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001DEAX()
{
    return GetCustom(0x0000001D, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001DEBX()
{
    return GetCustom(0x0000001D, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001DECX()
{
    return GetCustom(0x0000001D, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001DEDX()
{
    return GetCustom(0x0000001D, 0, 3);
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DEAX0_31_MaxSubleaf()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 0);

    return cpuInfo[0];
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DEBX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 0);

    return cpuInfo[1];
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 0);

    return cpuInfo[2];
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DEDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000001D, ECX=0x00000001: Intel AMX Tile Information - (palette 1)

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001DECX1EAX()
{
    return GetCustom(0x0000001D, 1, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001DECX1EBX()
{
    return GetCustom(0x0000001D, 1, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001DECX1ECX()
{
    return GetCustom(0x0000001D, 1, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001DECX1EDX()
{
    return GetCustom(0x0000001D, 1, 3);
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DECX1EAX0_15_TotalTileBytes()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 1);

    unsigned int totalTileBytes = ExtractBits(cpuInfo[0], 0, 16);

    return totalTileBytes;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DECX1EAX16_31_BytesPerTile()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 1);

    unsigned int bytesPerTile = ExtractBits(cpuInfo[0], 16, 16);

    return bytesPerTile;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DECX1EBX0_15_BytesPerRow()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 1);

    unsigned int totalTileBytes = ExtractBits(cpuInfo[1], 0, 16);

    return totalTileBytes;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DECX1EBX16_31_MaxNames()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 1);

    unsigned int bytesPerTile = ExtractBits(cpuInfo[1], 16, 16);

    return bytesPerTile;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DECX1ECX0_15_MaxRows()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 1);

    unsigned int totalTileBytes = ExtractBits(cpuInfo[2], 0, 16);

    return totalTileBytes;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DECX1ECX16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 1);

    unsigned int totalTileBytes = ExtractBits(cpuInfo[2], 16, 16);

    return totalTileBytes;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DECX1EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 1);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000001D, ECX=0x00000002: Intel AMX Tile Information - (palette 2)

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001DECX2EAX()
{
    return GetCustom(0x0000001D, 2, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001DECX2EBX()
{
    return GetCustom(0x0000001D, 2, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001DECX2ECX()
{
    return GetCustom(0x0000001D, 2, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001DECX2EDX()
{
    return GetCustom(0x0000001D, 2, 3);
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DECX2EAX0_7_AceMajorVersion()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 2);

    unsigned int aceMajorVersion = ExtractBits(cpuInfo[0], 0, 8);

    return aceMajorVersion;
}



extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DECX2EBX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 2);

    return cpuInfo[1];
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DECX2ECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 2);

    return cpuInfo[2];
}

extern "C" __declspec(dllexport) int __cdecl GetEAX0000001DECX2EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x0000001D, 2);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000001E: Intel AMX Tile Multiplier (TMUL) Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX1EEAX()
{
    return GetCustom(0x0000001E, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX1EEBX()
{
    return GetCustom(0x0000001E, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX1EECX()
{
    return GetCustom(0x0000001E, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX1EEDX()
{
    return GetCustom(0x0000001E, 0, 3);
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EEAX0_7_MaxNumRowsOrCols()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1E, 0);

    unsigned int tmulMaxk = ExtractBits(cpuInfo[0], 0, 8);

    return tmulMaxk;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX1EEAX8_23_MaxNumBytesPerCol()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1E, 0);

    unsigned int tmulMaxn = ExtractBits(cpuInfo[0], 8, 16);

    return tmulMaxn;
}

extern "C" __declspec(dllexport) bool __cdecl GetEAX1EECX1_EAX0_AMXINT8IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1E, 1);

    unsigned int amxInt8Supported = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)amxInt8Supported;
}

extern "C" __declspec(dllexport) bool __cdecl GetEAX1EECX1_EAX0_AMXBF16IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1E, 1);

    unsigned int amxBF16Supported = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)amxBF16Supported;
}

extern "C" __declspec(dllexport) bool __cdecl GetEAX1EECX1_EAX0_AMXComplexIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1E, 1);

    unsigned int amxComplexSupported = ExtractBits(cpuInfo[0], 2, 1);

    return (bool)amxComplexSupported;
}

extern "C" __declspec(dllexport) bool __cdecl GetEAX1EECX1_EAX0_AMXFP16IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1E, 1);

    unsigned int amxFP16Supported = ExtractBits(cpuInfo[0], 3, 1);

    return (bool)amxFP16Supported;
}

extern "C" __declspec(dllexport) bool __cdecl GetEAX1EECX1_EAX0_AMXFP8IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1E, 1);

    unsigned int amxFP8Supported = ExtractBits(cpuInfo[0], 4, 1);

    return (bool)amxFP8Supported;
}

extern "C" __declspec(dllexport) bool __cdecl GetEAX1EECX1_EAX0_AMXTransposeIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1E, 1);

    unsigned int amxTransposeSupported = ExtractBits(cpuInfo[0], 5, 1);

    return (bool)amxTransposeSupported;
}

extern "C" __declspec(dllexport) bool __cdecl GetEAX1EECX1_EAX0_AMXTF32IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1E, 1);

    unsigned int amxTF32Supported = ExtractBits(cpuInfo[0], 6, 1);

    return (bool)amxTF32Supported;
}

extern "C" __declspec(dllexport) bool __cdecl GetEAX1EECX1_EAX0_AMXAVX512IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1E, 1);

    unsigned int amxAVX512Supported = ExtractBits(cpuInfo[0], 7, 1);

    return (bool)amxAVX512Supported;
}

extern "C" __declspec(dllexport) bool __cdecl GetEAX1EECX1_EAX0_AMXMOVRSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x1E, 1);

    unsigned int amxMOVRSSupported = ExtractBits(cpuInfo[0], 8, 1);

    return (bool)amxMOVRSSupported;
}

#pragma endregion

#pragma region EAX=0x0000001F: Topology Enumeration Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001FEAX()
{
    return GetCustom(0x0000001F, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001FEBX()
{
    return GetCustom(0x0000001F, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001FECX()
{
    return GetCustom(0x0000001F, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX0000001FEDX()
{
    return GetCustom(0x0000001F, 0, 3);
}

#pragma endregion

#pragma region EAX=0x00000020: HRESET Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000020EAX()
{
    return GetCustom(0x00000020, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000020EBX()
{
    return GetCustom(0x00000020, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000020ECX()
{
    return GetCustom(0x00000020, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000020EDX()
{
    return GetCustom(0x00000020, 0, 3);
}

#pragma endregion

#pragma region EAX=0x00000021: TDX Software Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000021EAX()
{
    return GetCustom(0x00000021, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000021EBX()
{
    return GetCustom(0x00000021, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000021ECX()
{
    return GetCustom(0x00000021, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000021EDX()
{
    return GetCustom(0x00000021, 0, 3);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000021EAXHightestFunctionParameter()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000021, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000021EBXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0x00000021);

    char vendor[5];
    memcpy(vendor, &cpuInfo[1], 4); // EBX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000021ECXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0x00000021);

    char vendor[5];
    memcpy(vendor, &cpuInfo[2], 4); // ECX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000021EDXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0x00000021);

    char vendor[5];
    memcpy(vendor, &cpuInfo[3], 4); // EDX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000021EBXEDXECXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    // Call CPUID with EAX = 21 to get vendor string information
    __cpuid(cpuInfo, 0x00000021);

    // The vendor string is stored across EBX, EDX, and ECX in that order
    // EBX (4 bytes) + EDX (4 bytes) + ECX (4 bytes) = 12 bytes
    char vendor[13];
    memcpy(vendor, &cpuInfo[1], 4); // EBX
    memcpy(vendor + 4, &cpuInfo[3], 4); // EDX
    memcpy(vendor + 8, &cpuInfo[2], 4); // ECX
    vendor[12] = '\0'; // Null-terminate the string

    char* result = (char*)malloc(13);
    if (result) {
        strcpy_s(result, 13, vendor);
    }

    return result;
}

#pragma endregion

#pragma region EAX=0x00000022: Reserved

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000022FEAX()
{
    return GetCustom(0x00000022, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000022EBX()
{
    return GetCustom(0x00000022, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000022ECX()
{
    return GetCustom(0x00000022, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000022EDX()
{
    return GetCustom(0x00000022, 0, 3);
}

#pragma endregion

#pragma region EAX=0x00000023: Architectural perf mon extended information

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000023EAX()
{
    return GetCustom(0x00000023, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000023EBX()
{
    return GetCustom(0x00000023, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000023ECX()
{
    return GetCustom(0x00000023, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000023EDX()
{
    return GetCustom(0x00000023, 0, 3);
}

#pragma endregion

#pragma region EAX=0x00000024, ECX=0x00000000: AVX10 Converged Vector ISA

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000024EAX()
{
    return GetCustom(0x00000024, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000024EBX()
{
    return GetCustom(0x00000024, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000024ECX()
{
    return GetCustom(0x00000024, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000024EDX()
{
    return GetCustom(0x00000024, 0, 3);
}

/* Max sub-leaf. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000024_EAX0_31_MaxSubLeaf()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000024, 0x00000000);

    return cpuInfo[0];
}

/* AVX10 version. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000024EBX0_7_AVX10Version()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000024, 0x00000000);

    unsigned int avx10Version = ExtractBits(cpuInfo[1], 0, 8);

    return avx10Version;
}

/* AVX10 version. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000024EBX8_15_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000024, 0x00000000);

    unsigned int reserved = ExtractBits(cpuInfo[1], 8, 8);

    return reserved;
}

/* VL128. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000024_EBX16_VL128IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000024, 0x00000000);

    unsigned int vl128Supported = ExtractBits(cpuInfo[1], 16, 1);

    return (bool)vl128Supported;
}

/* VL256. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000024_EBX17_VL256IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000024, 0x00000000);

    unsigned int vl256Supported = ExtractBits(cpuInfo[1], 17, 1);

    return (bool)vl256Supported;
}

/* VL512. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000024_EBX18_VL512IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000024, 0x00000000);

    unsigned int vl512Supported = ExtractBits(cpuInfo[1], 18, 1);

    return (bool)vl512Supported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000024EBX19_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000024, 0x00000000);

    unsigned int reserved = ExtractBits(cpuInfo[1], 19, 13);

    return reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000024_ECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000024, 0x00000000);

    return cpuInfo[2];
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000024_EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000024, 0x00000000);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x00000024, ECX=0x00000001 to n: Discrete AVX10 Features

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000024ECXNEAX(int n)
{
    return GetCustom(0x00000024, n, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000024ECXNEBX(int n)
{
    return GetCustom(0x00000024, n, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000024ECXNECX(int n)
{
    return GetCustom(0x00000024, n, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000024ECXNEDX(int n)
{
    return GetCustom(0x00000024, n, 3);
}

#pragma endregion

#pragma region EAX=0x00000025-EAX=0x00000026: Reserved

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000025FEAX()
{
    return GetCustom(0x00000025, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000025EBX()
{
    return GetCustom(0x00000025, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000025ECX()
{
    return GetCustom(0x00000025, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000025EDX()
{
    return GetCustom(0x00000025, 0, 3);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000026FEAX()
{
    return GetCustom(0x00000026, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000026EBX()
{
    return GetCustom(0x00000026, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000026ECX()
{
    return GetCustom(0x00000026, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000026EDX()
{
    return GetCustom(0x00000026, 0, 3);
}

#pragma endregion

#pragma region EAX=0x00000027, ECX=0x00000000: Asymmetric RDT-M (QoS monitoring) enumeration - (main)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000027EAX()
{
    return GetCustom(0x00000027, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000027EBX()
{
    return GetCustom(0x00000027, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000027ECX()
{
    return GetCustom(0x00000027, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000027EDX()
{
    return GetCustom(0x00000027, 0, 3);
}

/* EAX */
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000027_EAX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, 0x00000000);

    return cpuInfo[0];
}

/* EBX */
/* Maximum range (zero-based) of RMID within this physical processor of all types. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000027_EBX0_31_MaxRangeOfRMIDWithinThisPhysicalProcessorOfAllTypes()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, 0x00000000);

    return cpuInfo[1];
}

/* ECX */
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000027_ECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, 0x00000000);

    return cpuInfo[2];
}

/* EDX */
/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000027_EDX0_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, 0x00000000);

    unsigned int reserved = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)reserved;
}

/* L3 cache QoS monitoring. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000027_EDX1_L3CacheQoSMonitoringIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, 0x00000000);

    unsigned int l3CacheQoSMonitoringSupported = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)l3CacheQoSMonitoringSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000027EDX2_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, 0x00000000);

    unsigned int reserved = ExtractBits(cpuInfo[3], 2, 30);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x00000027, ECX=0x0000000N: Asymmetric RDT - M(QoS monitoring) enumeration - (L3)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000027ECXNEAX(int n)
{
    return GetCustom(0x00000027, n, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000027ECXNEBX(int n)
{
    return GetCustom(0x00000027, n, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000027ECXNECX(int n)
{
    return GetCustom(0x00000027, n, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000027ECXNEDX(int n)
{
    return GetCustom(0x00000027, n, 3);
}

/* EAX */
/* Counter width, offset from 24 bits (if 0, use FMS to pick the width). */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000027_ECXN_EAX0_7_CounterWidth(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, n);
    unsigned int counterWidth = ExtractBits(cpuInfo[1], 0, 8);

    return counterWidth;
}

/* Counter bit 61 is overflow bit. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000027_ECXN_EAX8_CounterBit61IsOverflowBit(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, n);

    unsigned int counterBit61IsOverflowBit = ExtractBits(cpuInfo[1], 8, 1);

    return (bool)counterBit61IsOverflowBit;
}

/* Non-CPU agent present, supporting Intel RDT CMT. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000027_ECXN_EAX9_NonCPUAgentPresentSupportingIntelRDTCMT(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, n);

    unsigned int nonCPUAgentPresentSupportingIntelRDTCMT = ExtractBits(cpuInfo[1], 9, 1);

    return (bool)nonCPUAgentPresentSupportingIntelRDTCMT;
}

/* Non-CPU agent present, supporting Intel RDT MBM. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000027_ECXN_EAX10_NonCPUAgentPresentSupportingIntelRDTMBM(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, n);

    unsigned int nonCPUAgentPresentSupportingIntelRDTMBM = ExtractBits(cpuInfo[1], 10, 1);

    return (bool)nonCPUAgentPresentSupportingIntelRDTMBM;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000027_ECXN_EAX11_31_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, n);
    unsigned int reserved = ExtractBits(cpuInfo[1], 11, 21);

    return reserved;
}

/* EBX */
/* Conversion factor from QM_CTR value to occupancy metric (bytes). */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000027_EBX0_31_ConversionFactorFromQM_CTRValueToOccupancyMetricBytes(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, n);

    return cpuInfo[1];
}

/* ECX */
/* Maximum range (zero-based) of RMID within this resource type. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000027_ECX0_31_MaxRangeOfRMIDWithinThisResourceType(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, n);

    return cpuInfo[2];
}

/* EDX */
/* L3 occupancy monitoring. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000027_ECXN_EDX0_L3_OccupancyMonitoringIsSupported(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, n);

    unsigned int l3OccupancyMonitoringSupported = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)l3OccupancyMonitoringSupported;
}

/* L3 total external bandwidth monitoring. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000027_ECXN_EDX1_L3_TotalExternalBandwidthMonitoringIsSupported(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, n);

    unsigned int l3TotalExternalBandwidthMonitoringSupported = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)l3TotalExternalBandwidthMonitoringSupported;
}

/* L3 local external bandwidth monitoring. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000027_ECXN_EDX2_L3_LocalExternalBandwidthMonitoringIsSupported(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, n);

    unsigned int l3LocalExternalBandwidthMonitoringSupported = ExtractBits(cpuInfo[3], 2, 1);

    return (bool)l3LocalExternalBandwidthMonitoringSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000027_ECXN_EDX3_31_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000027, n);
    unsigned int reserved = ExtractBits(cpuInfo[3], 3, 29);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x00000028: Asymmetric RDT-A (QoS allocation) enumeration

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000028EAX()
{
    return GetCustom(0x00000028, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000028EBX()
{
    return GetCustom(0x00000028, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000028ECX()
{
    return GetCustom(0x00000028, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000028EDX()
{
    return GetCustom(0x00000028, 0, 3);
}

#pragma endregion

#pragma region EAX=0x00000029: APX Information - ECX= sub-leaf to query (0...n as per EAX reported by sub-leaf 0)

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000029_ECXN_EAX(int n)
{
    return GetCustom(0x00000029, n, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000029_ECXN_EBX(int n)
{
    return GetCustom(0x00000029, n, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000029_ECXN_ECX(int n)
{
    return GetCustom(0x00000029, n, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00000029_ECXN_EDX(int n)
{
    return GetCustom(0x00000029, n, 3);
}

/* Max sub-leaf. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000029_ECXN_EAX_0_31_MaxSubleaf(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000029, n);

    return cpuInfo[0];
}

/* APX_NCI_NDD_NF. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX00000029_ECXN_EBX0_APX_NCI_NDD_NFIsSupported(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000029, n);

    unsigned int aPX_NCI_NDD_NFSupported = ExtractBits(cpuInfo[1], 0, 1);

    return (bool)aPX_NCI_NDD_NFSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000029_ECXN_EBX1_31_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000029, n);
    unsigned int reserved = ExtractBits(cpuInfo[1], 1, 31);

    return reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000029_ECXN_ECX_0_31_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000029, n);

    return cpuInfo[2];
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX00000029_ECXN_EDX_0_31_Reserved(int n)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x00000029, n);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x0000002A-EAX=0x00000037: Reserved

// TODO: 

#pragma endregion

#pragma region EAX=0x00005A48-EAX=0x00005A4D: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x00005A4E: Rise mP6 prank leaf

extern "C" __declspec(dllexport) char* __cdecl GetEAX00005A4EEAX()
{
    return GetCustom(0x00005A4E, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00005A4EEBX()
{
    return GetCustom(0x00005A4E, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00005A4EECX()
{
    return GetCustom(0x00005A4E, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX00005A4EEDX()
{
    return GetCustom(0x00005A4E, 0, 3);
}

#pragma endregion

#pragma region EAX=0x00005A4F: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x20000000: Highest Xeon Phi Function Implemented / Maximum Supported Leaf

extern "C" __declspec(dllexport) char* __cdecl GetEAX20000000EAX()
{
    return GetCustom(0x20000000, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX20000000EBX()
{
    return GetCustom(0x20000000, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX20000000ECX()
{
    return GetCustom(0x20000000, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX20000000EDX()
{
    return GetCustom(0x20000000, 0, 3);
}

extern "C" __declspec(dllexport) int __cdecl GetEAX20000000EAX_HighestXeonPhiFunctionImplemented()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x20000000, 0);

    return cpuInfo[0];
}

#pragma endregion

#pragma region EAX=0x20000001: Xeon Phi Feature Bits / Processor Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX20000001EAX()
{
    return GetCustom(0x20000001, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX20000001EBX()
{
    return GetCustom(0x20000001, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX20000001ECX()
{
    return GetCustom(0x20000001, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX20000001EDX()
{
    return GetCustom(0x20000001, 0, 3);
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX20000001_EDX0_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x20000001, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)reservedSupported;
}

/* L1OM - L1OM (62h/D6h), V0...31, K0...7, transform modifiers, VSIB512, disp8*N. */
extern "C" __declspec(dllexport) int __cdecl GetEAX20000001_EDX1_L1OM()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x20000001, 0);

    unsigned int l1OMSupported = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)l1OMSupported;
}

/* L1OM_D6_EN - L1OM opcode map D6h enabled. */
extern "C" __declspec(dllexport) int __cdecl GetEAX20000001_EDX2_L1OM_D6_EN()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x20000001, 0);

    unsigned int l1OMD6ENSupported = ExtractBits(cpuInfo[3], 2, 1);

    return (bool)l1OMD6ENSupported;
}

/* L1OM_62_EN - L1OM opcode map D6h enabled. */
extern "C" __declspec(dllexport) int __cdecl GetEAX20000001_EDX2_L1OM_62_EN()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x20000001, 0);

    unsigned int l1OM62ENSupported = ExtractBits(cpuInfo[3], 3, 1);

    return (bool)l1OM62ENSupported;
}

/* K1OM - MVEX (62h), ZMM0...31, K0...7, transform modifiers, VSIB512, disp8*N. */
extern "C" __declspec(dllexport) int __cdecl GetEAX20000001_EDX2_K1OM()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x20000001, 0);

    unsigned int k1OMSupported = ExtractBits(cpuInfo[3], 4, 1);

    return (bool)k1OMSupported;
}

/* 5-31 Reserved */

#pragma endregion

#pragma region EAX=0x20000002-EAX=0x20000007: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x40000000: Reserved for Hypervisors - Vendor

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000000EAX()
{
    return GetCustom(0x40000000, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000000EBX()
{
    return GetCustom(0x40000000, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000000ECX()
{
    return GetCustom(0x40000000, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000000EDX()
{
    return GetCustom(0x40000000, 0, 3);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000000EAXHightestFunctionParameter()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000000, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000000EBXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0x40000000);

    char vendor[5];
    memcpy(vendor, &cpuInfo[1], 4); // EBX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000000ECXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0x40000000);

    char vendor[5];
    memcpy(vendor, &cpuInfo[2], 4); // ECX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000000EDXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0x40000000);

    char vendor[5];
    memcpy(vendor, &cpuInfo[3], 4); // EDX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;
}

#pragma endregion

#pragma region EAX=0x40000001: Reserved for Hypervisors - Interface

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000001EAX()
{
    return GetCustom(0x40000001, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000001EBX()
{
    return GetCustom(0x40000001, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000001ECX()
{
    return GetCustom(0x40000001, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000001EDX()
{
    return GetCustom(0x40000001, 0, 3);
}

extern "C" __declspec(dllexport) int __cdecl GetEAX40000001EAX_InterfaceSignature()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000001, 0);

    return cpuInfo[0];
}

extern "C" __declspec (dllexport) char* __cdecl GetEAX40000001EAX_InterfaceSignatureString()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0x40000001);

    char vendor[5];
    memcpy(vendor, &cpuInfo[0], 4); // EAX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;

}

#pragma endregion

#pragma region EAX=0x40000002: Reserved for Hypervisors - Version

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000002EAX()
{
    return GetCustom(0x40000002, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000002EBX()
{
    return GetCustom(0x40000002, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000002ECX()
{
    return GetCustom(0x40000002, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000002EDX()
{
    return GetCustom(0x40000002, 0, 3);
}

extern "C" __declspec(dllexport) int __cdecl GetEAX40000002_EAX_0_31_BuildNumber()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000002, 0);

    return cpuInfo[0];
}

extern "C" __declspec(dllexport) int __cdecl GetEAX40000002_EBX_0_15_MinorVersion()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000002, 0);

    unsigned int minorVersion = ExtractBits(cpuInfo[1], 0, 16);

    return minorVersion;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX40000002_EBX_16_31_MajorVersion()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000002, 0);

    unsigned int majorVersion = ExtractBits(cpuInfo[1], 16, 16);

    return majorVersion;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX40000002_ECX_0_31_ServicePack()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000002, 0);

    return cpuInfo[2];
}

extern "C" __declspec(dllexport) int __cdecl GetEAX40000002_EDX_0_23_ServiceNumber()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000002, 0);

    unsigned int serviceNumber = ExtractBits(cpuInfo[3], 0, 23);

    return serviceNumber;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX40000002_EDX_24_31_ServiceBranch()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000002, 0);

    unsigned int serviceBranch = ExtractBits(cpuInfo[3], 24, 8);

    return serviceBranch;
}

#pragma endregion

#pragma region EAX=0x40000003: Reserved for Hypervisors - Description of features based on current privileges (=virtual MSRs)

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000003EAX()
{
    return GetCustom(0x40000003, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000003EBX()
{
    return GetCustom(0x40000003, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000003ECX()
{
    return GetCustom(0x40000003, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000003EDX()
{
    return GetCustom(0x40000003, 0, 3);
}

/* EAX */
/* VP runtime. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX0_VPRuntimeIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int vpRuntimeSupported = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)vpRuntimeSupported;
}

/* Partition Reference Counter. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX1_PartitionReferenceCounterIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int partitionReferenceCounterSupported = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)partitionReferenceCounterSupported;
}

/* Basic SyncIC MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX2_BasicSyncICMSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int basicSyncICMSRsSupported = ExtractBits(cpuInfo[0], 2, 1);

    return (bool)basicSyncICMSRsSupported;
}

/* Synthetic Timer MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX3_SyntheticTimerMSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int syntheticTimerMSRsSupported = ExtractBits(cpuInfo[0], 3, 1);

    return (bool)syntheticTimerMSRsSupported;
}

/* APIC Access MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX4_APICAccessMSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int apicAccessMSRsSupported = ExtractBits(cpuInfo[0], 4, 1);

    return (bool)apicAccessMSRsSupported;
}

/* Hypercall MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX5_HypercallMSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int hypercallMSRsSupported = ExtractBits(cpuInfo[0], 5, 1);

    return (bool)hypercallMSRsSupported;
}

/* Access Virtual Processor Index MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX6_AccessVirtualProcessorIndexMSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int accessVirtualProcessorIndexMSRsSupported = ExtractBits(cpuInfo[0], 6, 1);

    return (bool)accessVirtualProcessorIndexMSRsSupported;
}

/* Virtual System Reset MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX7_VirtualSystemResetMSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int virtualSystemResetMSRsSupported = ExtractBits(cpuInfo[0], 7, 1);

    return (bool)virtualSystemResetMSRsSupported;
}

/* Access Statistics Pages MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX8_AccessStatisticsPagesMSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int accessStatisticsPagesMSRsSupported = ExtractBits(cpuInfo[0], 8, 1);

    return (bool)accessStatisticsPagesMSRsSupported;
}

/* Partition Reference TSC MSR. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX9_PartitionReferenceTSCMSRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int partitionReferenceTSCMSRsSupported = ExtractBits(cpuInfo[0], 9, 1);

    return (bool)partitionReferenceTSCMSRsSupported;
}

/* Virtual Guest Idle State MSR. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX10_VirtualGuestIdleStateMSRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int virtualGuestIdleStateMSRsSupported = ExtractBits(cpuInfo[0], 10, 1);

    return (bool)virtualGuestIdleStateMSRsSupported;
}

/* Timer Frequency MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX11_TimerFrequencyMSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int timerFrequencyMSRsSupported = ExtractBits(cpuInfo[0], 11, 1);

    return (bool)timerFrequencyMSRsSupported;
}

/* Debug MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX12_DebugMSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int debugMSRsSupported = ExtractBits(cpuInfo[0], 12, 1);

    return (bool)debugMSRsSupported;
}

/* Reenlightenment Control. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX13_ReenlightenmentControlIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reenlightenmentControlSupported = ExtractBits(cpuInfo[0], 13, 1);

    return (bool)reenlightenmentControlSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX14_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 14, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX15_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 15, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 16, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX17_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 17, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX18_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 18, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX19_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 19, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX20_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 20, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX21_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 21, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX22_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 22, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX23_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 23, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 24, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 25, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 26, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 27, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 28, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 29, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 30, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EAX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 31, 1);

    return (bool)reservedSupported;
}

/* EBX */
/* CreatePartition. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX0_CreatePartitionIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int createPartitionSupported = ExtractBits(cpuInfo[1], 0, 1);

    return (bool)createPartitionSupported;
}

/* AccessPartitionId. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX1_AccessPartitionIdIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int accessPartitionIdSupported = ExtractBits(cpuInfo[1], 1, 1);

    return (bool)accessPartitionIdSupported;
}

/* AccessMemoryPool. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX2_AccessMemoryPoolIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int accessMemoryPoolSupported = ExtractBits(cpuInfo[1], 2, 1);

    return (bool)accessMemoryPoolSupported;
}

/* AdjustMessageBuffers. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX3_AdjustMessageBuffersIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int adjustMessageBuffersSupported = ExtractBits(cpuInfo[1], 3, 1);

    return (bool)adjustMessageBuffersSupported;
}

/* PostMessages. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX4_PostMessagesIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int postMessagesSupported = ExtractBits(cpuInfo[1], 4, 1);

    return (bool)postMessagesSupported;
}

/* SignalEvents. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX5_SignalEventsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int signalEventsSupported = ExtractBits(cpuInfo[1], 5, 1);

    return (bool)signalEventsSupported;
}

/* CreatePort. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX6_CreatePortIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int createPortSupported = ExtractBits(cpuInfo[1], 6, 1);

    return (bool)createPortSupported;
}

/* ConnectPort. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX7_ConnectPortIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int connectPortSupported = ExtractBits(cpuInfo[1], 7, 1);

    return (bool)connectPortSupported;
}

/* AccessStats. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX8_AccessStatsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int accessStatsSupported = ExtractBits(cpuInfo[1], 8, 1);

    return (bool)accessStatsSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX9_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 9, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX10_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 10, 1);

    return (bool)reservedSupported;
}

/* Debugging. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX11_DebuggingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int debuggingSupported = ExtractBits(cpuInfo[1], 11, 1);

    return (bool)debuggingSupported;
}

/* CpuManagement. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX12_CpuManagementIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int cpuManagementSupported = ExtractBits(cpuInfo[1], 12, 1);

    return (bool)cpuManagementSupported;
}

/* ConfigureProfiler. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX13_ConfigureProfilerIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int configureProfilerSupported = ExtractBits(cpuInfo[1], 13, 1);

    return (bool)configureProfilerSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX14_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 14, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX15_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 15, 1);

    return (bool)reservedSupported;
}

/* AccessVSM. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX16_AccessVSMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int accessVSMSupported = ExtractBits(cpuInfo[1], 16, 1);

    return (bool)accessVSMSupported;
}

/* AccessVpRegisters. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX17_AccessVpRegistersIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int accessVpRegistersSupported = ExtractBits(cpuInfo[1], 17, 1);

    return (bool)accessVpRegistersSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX18_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 18, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX19_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 19, 1);

    return (bool)reservedSupported;
}

/* EnableExtendedHypercalls. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX20_EnableExtendedHypercallsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int enableExtendedHypercallsSupported = ExtractBits(cpuInfo[1], 20, 1);

    return (bool)enableExtendedHypercallsSupported;
}

/* StartVirtualProcessor. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX21_StartVirtualProcessorIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int startVirtualProcessorSupported = ExtractBits(cpuInfo[1], 21, 1);

    return (bool)startVirtualProcessorSupported;
}

/* Isolation. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX22_IsolationIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int isolationSupported = ExtractBits(cpuInfo[1], 22, 1);

    return (bool)isolationSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX23_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 23, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 24, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 25, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 26, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 27, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 28, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 29, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 30, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EBX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 31, 1);

    return (bool)reservedSupported;
}

/* ECX */
extern "C" __declspec(dllexport) int __cdecl Get40000003ECX0_3_MaximumProcessorPowerState()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int maximumProcessorPowerState = ExtractBits(cpuInfo[2], 0, 4);

    return maximumProcessorPowerState;
}

/* HPET is required to enter C3. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX4_HPETIsRequiredToEnterC3()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int hpetRequired = ExtractBits(cpuInfo[2], 4, 1);

    return (bool)hpetRequired;
}

/* Invariant MPERF. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX5_InvariantMPERFIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int invariantMPERFSupported = ExtractBits(cpuInfo[2], 5, 1);

    return (bool)invariantMPERFSupported;
}

/* Supervisor Shadow Stack. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX6_SupervisorShadowStackIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int supervisorShadowStackSupported = ExtractBits(cpuInfo[2], 6, 1);

    return (bool)supervisorShadowStackSupported;
}

/* Architectural PMU. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX7_ArchitecturalPMUIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int architecturalPMUSupported = ExtractBits(cpuInfo[2], 7, 1);

    return (bool)architecturalPMUSupported;
}

/* Exception Trap Intercept. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX8_ExceptionTrapInterceptIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int exceptionTrapInterceptSupported = ExtractBits(cpuInfo[2], 8, 1);

    return (bool)exceptionTrapInterceptSupported;
}

/* HV VP dispatch interrupt injection. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX9_HVVPDispatchInterruptInjectionIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int hvVPDispatchInterruptInjectionSupported = ExtractBits(cpuInfo[2], 9, 1);

    return (bool)hvVPDispatchInterruptInjectionSupported;
}

/* HV VP GHCB root mapping. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX10_HVVPGHCBRootMappingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int hvVPGHCBRootMappingSupported = ExtractBits(cpuInfo[2], 10, 1);

    return (bool)hvVPGHCBRootMappingSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX11_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 11, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX12_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 12, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX13_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 13, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX14_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 14, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX15_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 15, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 16, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX17_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 17, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX18_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 18, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX19_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 19, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX20_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 20, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX21_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 21, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX22_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 22, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX23_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 23, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 24, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 25, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 26, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 27, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 28, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 29, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 30, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003ECX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 31, 1);

    return (bool)reservedSupported;
}

/* EDX */
/* Deprecated (was: MWAIT). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX0_DeprecatedMWAITIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int deprecatedMWAITSupported = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)deprecatedMWAITSupported;
}

/* Guest Debugging. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX1_GuestDebuggingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int guestDebuggingSupported = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)guestDebuggingSupported;
}

/* Performance Monitor. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX2_PerformanceMonitorIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int performanceMonitorSupported = ExtractBits(cpuInfo[3], 2, 1);

    return (bool)performanceMonitorSupported;
}

/* Physical CPU dynamic partitioning events. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX3_PhysicalCPUDynamicPartitioningEventsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int physicalCPUDynamicPartitioningEventsSupported = ExtractBits(cpuInfo[3], 3, 1);

    return (bool)physicalCPUDynamicPartitioningEventsSupported;
}

/* Hypercall input parameter block via XMM. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX4_HypercallInputParameterBlockViaXMMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int hypercallInputParameterBlockViaXMMSupported = ExtractBits(cpuInfo[3], 4, 1);

    return (bool)hypercallInputParameterBlockViaXMMSupported;
}

/* Virtual guest idle state. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX5_VirtualGuestIdleStateIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int virtualGuestIdleStateSupported = ExtractBits(cpuInfo[3], 5, 1);

    return (bool)virtualGuestIdleStateSupported;
}

/* Hypervisor sleep state. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX6_HypervisorSleepStateIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int hypervisorSleepStateSupported = ExtractBits(cpuInfo[3], 6, 1);

    return (bool)hypervisorSleepStateSupported;
}

/* Query NUMA distances. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX7_QueryNUMADistancesIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int queryNUMADistancesSupported = ExtractBits(cpuInfo[3], 7, 1);

    return (bool)queryNUMADistancesSupported;
}

/* Determine timer frequencies. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX8_DetermineTimerFrequenciesIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int determineTimerFrequenciesSupported = ExtractBits(cpuInfo[3], 8, 1);

    return (bool)determineTimerFrequenciesSupported;
}

/* Inject synthetic MCs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX9_InjectSyntheticMCsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int injectSyntheticMCsSupported = ExtractBits(cpuInfo[3], 9, 1);

    return (bool)injectSyntheticMCsSupported;
}

/* Guest crash MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX10_GuestCrashMSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int guestCrashMSRsSupported = ExtractBits(cpuInfo[3], 10, 1);

    return (bool)guestCrashMSRsSupported;
}

/* Debug MSRs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX11_DebugMSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int debugMSRsSupported = ExtractBits(cpuInfo[3], 11, 1);

    return (bool)debugMSRsSupported;
}

/* NPIEP. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX12_NPIEPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int npiepSupported = ExtractBits(cpuInfo[3], 12, 1);

    return (bool)npiepSupported;
}

/* DisableHypervisor. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX13_DisableHypervisorIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int disableHypervisorSupported = ExtractBits(cpuInfo[3], 13, 1);

    return (bool)disableHypervisorSupported;
}

/* ExtendedGvaRangesForFlushVirtualAddressList. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX14_ExtendedGvaRangesForFlushVirtualAddressListIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int extendedGvaRangesForFlushVirtualAddressListSupported = ExtractBits(cpuInfo[3], 14, 1);

    return (bool)extendedGvaRangesForFlushVirtualAddressListSupported;
}

/* Hypercall output via XMM. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX15_HypercallOutputViaXMMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int hypercallOutputViaXMMSupported = ExtractBits(cpuInfo[3], 15, 1);

    return (bool)hypercallOutputViaXMMSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 16, 1);

    return (bool)reservedSupported;
}

/* SintPollingMode. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX17_SintPollingModeIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int sintPollingModeSupported = ExtractBits(cpuInfo[3], 17, 1);

    return (bool)sintPollingModeSupported;
}

/* Hypercall MSR lock. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX18_HypercallMSRLockIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int hypercallMSRLockSupported = ExtractBits(cpuInfo[3], 18, 1);

    return (bool)hypercallMSRLockSupported;
}

/* Use direct synthetic timers. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX19_UseDirectSyntheticTimersIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int useDirectSyntheticTimersSupported = ExtractBits(cpuInfo[3], 19, 1);

    return (bool)useDirectSyntheticTimersSupported;
}

/* PAT registers for VSM. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX20_PATRegistersForVSMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int patRegistersForVSMSupported = ExtractBits(cpuInfo[3], 20, 1);

    return (bool)patRegistersForVSMSupported;
}

/* BNDCFGS register for VSM. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX21_BNDCFGSRegisterForVSMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int bndcfgsRegisterForVSMSupported = ExtractBits(cpuInfo[3], 21, 1);

    return (bool)bndcfgsRegisterForVSMSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX22_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 22, 1);

    return (bool)reservedSupported;
}

/* Synthetic time unhalted timer. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX23_SyntheticTimeUnhaltedTimerIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int syntheticTimeUnhaltedTimerSupported = ExtractBits(cpuInfo[3], 23, 1);

    return (bool)syntheticTimeUnhaltedTimerSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 24, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 25, 1);

    return (bool)reservedSupported;
}

/* LBR. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX26_LBRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int lbrSupported = ExtractBits(cpuInfo[3], 26, 1);

    return (bool)lbrSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 27, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 28, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 29, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 30, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000003EDX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000003, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[3], 31, 1);

    return (bool)reservedSupported;
}

#pragma endregion

#pragma region EAX=0x40000004: Reserved for Hypervisors - Recommendations

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000004EAX()
{
    return GetCustom(0x40000004, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000004EBX()
{
    return GetCustom(0x40000004, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000004ECX()
{
    return GetCustom(0x40000004, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000004EDX()
{
    return GetCustom(0x40000004, 0, 3);
}

// EAX
/* Hypercall for address space switch. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX0_HypercallForAddressSpaceSwitchIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int hypercallForAddressSpaceSwitchSupported = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)hypercallForAddressSpaceSwitchSupported;
}

/* Hypercall for local TLB flush. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX1_HypercallForLocalTLBFlushIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int hypercallForLocalTLBFlushSupported = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)hypercallForLocalTLBFlushSupported;
}

/* Hypercall for remote TLB flush. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX2_HypercallForRemoteTLBFlushIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int hypercallForRemoteTLBFlushSupported = ExtractBits(cpuInfo[0], 2, 1);

    return (bool)hypercallForRemoteTLBFlushSupported;
}

/* MSRs for APIC EOI/ICR/TPR. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX3_MSRsForAPICEOIICRTPRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int msrsForAPICEOIICRTPRSupported = ExtractBits(cpuInfo[0], 3, 1);

    return (bool)msrsForAPICEOIICRTPRSupported;
}

/* MSR for system reset. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX4_MSRForSystemResetIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int msrForSystemResetSupported = ExtractBits(cpuInfo[0], 4, 1);

    return (bool)msrForSystemResetSupported;
}

/* Relaxed timing – disable watchdogs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX5_RelaxedTimingDisableWatchdogsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int relaxedTimingDisableWatchdogsSupported = ExtractBits(cpuInfo[0], 5, 1);

    return (bool)relaxedTimingDisableWatchdogsSupported;
}

/* DMA remapping. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX6_DMARemappingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int dmaRemappingSupported = ExtractBits(cpuInfo[0], 6, 1);

    return (bool)dmaRemappingSupported;
}

/* Interrupt remapping. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX7_InterruptRemappingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int interruptRemappingSupported = ExtractBits(cpuInfo[0], 7, 1);

    return (bool)interruptRemappingSupported;
}

/* Reserved (was: x2APIC MSRs). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX8_ReservedWasX2APICMSRsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedWasX2APICMSRsSupported = ExtractBits(cpuInfo[0], 8, 1);

    return (bool)reservedWasX2APICMSRsSupported;
}

/* Deprecate AutoEOI. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX9_DeprecateAutoEOIIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int deprecateAutoEOISupported = ExtractBits(cpuInfo[0], 9, 1);

    return (bool)deprecateAutoEOISupported;
}

/* Hypercall for SyntheticClusterIpi. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX10_HypercallForSyntheticClusterIpiIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int hypercallForSyntheticClusterIpiSupported = ExtractBits(cpuInfo[0], 10, 1);

    return (bool)hypercallForSyntheticClusterIpiSupported;
}

/* Newer ExProcessorMasks interface. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX11_NewerExProcessorMasksInterfaceIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int newerExProcessorMasksInterfaceSupported = ExtractBits(cpuInfo[0], 11, 1);

    return (bool)newerExProcessorMasksInterfaceSupported;
}

/* HV is nested within a Hyper-V partition. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX12_HVIsNestedWithinAHyperVPartitionIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int hvIsNestedWithinAHyperVPartitionSupported = ExtractBits(cpuInfo[0], 12, 1);

    return (bool)hvIsNestedWithinAHyperVPartitionSupported;
}

/* Use INT for MBEC system calls. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX13_UseINTForMBECSystemCallsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int useINTForMBECSystemCallsSupported = ExtractBits(cpuInfo[0], 13, 1);

    return (bool)useINTForMBECSystemCallsSupported;
}

/* Use nested HV using enlightened VMCS interface (see 4000_000Ah). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX14_UseNestedHVUsingEnlightenedVMCSInterfaceIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int useNestedHVUsingEnlightenedVMCSInterfaceSupported = ExtractBits(cpuInfo[0], 14, 1);

    return (bool)useNestedHVUsingEnlightenedVMCSInterfaceSupported;
}

/* UseSyncedTimeline – consume root QueryPerformanceCounter bias. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX15_UseSyncedTimelineConsumeRootQueryPerformanceCounterBiasIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int useSyncedTimelineConsumeRootQueryPerformanceCounterBiasSupported = ExtractBits(cpuInfo[0], 15, 1);

    return (bool)useSyncedTimelineConsumeRootQueryPerformanceCounterBiasSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 16, 1);

    return (bool)reservedSupported;
}

/* Use CR4.PGE toggle to flush entire TLB (when faster than hypercall). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX17_UseCR4PGEToggleToFlushEntireTLBIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int useCR4PGEToggleToFlushEntireTLBSupported = ExtractBits(cpuInfo[0], 17, 1);

    return (bool)useCR4PGEToggleToFlushEntireTLBSupported;
}

/* NoNonArchitecturalCoreSharing (avoid STIBP overhead). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX18_NoNonArchitecturalCoreSharingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int noNonArchitecturalCoreSharingSupported = ExtractBits(cpuInfo[0], 18, 1);

    return (bool)noNonArchitecturalCoreSharingSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX19_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 19, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX20_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 20, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX21_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 21, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX22_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 22, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX23_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 23, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 24, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 25, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 26, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 27, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 28, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 29, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 30, 1);

    return (bool)reservedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000004EAX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 31, 1);

    return (bool)reservedSupported;
}

// EBX
/* Recommended spinlock failure retries (FFFF_FFFFh = -1 = never). */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000004EBX0_31_RecommendedSpinlockFailureRetries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    return cpuInfo[1];
}

// ECX
/* ImplementedPhysicalAddressBits. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000004ECX0_6_ImplementedPhysicalAddressBits()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int implementedPhysicalAddressBits = ExtractBits(cpuInfo[2], 0, 7);

    return implementedPhysicalAddressBits;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000004ECX7_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 7, 25);

    return reserved;
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000004EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000004, 0);

    return cpuInfo[3];
}


#pragma endregion

#pragma region EAX=0x40000005: Reserved for Hypervisors - Limits

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000005EAX()
{
    return GetCustom(0x40000005, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000005EBX()
{
    return GetCustom(0x40000005, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000005ECX()
{
    return GetCustom(0x40000005, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000005EDX()
{
    return GetCustom(0x40000005, 0, 3);
}

/* Maximum supported virtual processors. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000005EAX0_31_MaximumSupportedVirtualProcessors()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000005, 0);

    return cpuInfo[0];
}

/* Maximum supported logical processors. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000005EBX0_31_MaximumSupportedLogicalProcessors()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000005, 0);

    return cpuInfo[1];
}

/* Maximum supported physical interrupt vectors for remapping. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000005ECX0_31_MaximumSupportedPhysicalInterruptVectorsForRemapping()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000005, 0);

    return cpuInfo[2];
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000005EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000005, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x40000006: Reserved for Hypervisors - Hardware Features detected and in use

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000006EAX()
{
    return GetCustom(0x40000006, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000006EBX()
{
    return GetCustom(0x40000006, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000006ECX()
{
    return GetCustom(0x40000006, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000006EDX()
{
    return GetCustom(0x40000006, 0, 3);
}

// EAX
/* APIC overlay assist. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX0_APICOverlayAssistIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int apicOverlayAssist = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)apicOverlayAssist;
}

/* MSR bitmaps. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX1_MSRBitmapsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int msrBitmaps = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)msrBitmaps;
}

/* Architectural performance counter. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX2_ArchitecturalPerformanceCounterIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int architecturalPerformanceCounter = ExtractBits(cpuInfo[0], 2, 1);

    return (bool)architecturalPerformanceCounter;
}

/* Second level address translation. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX3_SecondLevelAddressTranslationIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int secondLevelAddressTranslation = ExtractBits(cpuInfo[0], 3, 1);

    return (bool)secondLevelAddressTranslation;
}

/* DMA remapping. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX4_DMARemappingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int dmaRemapping = ExtractBits(cpuInfo[0], 4, 1);

    return (bool)dmaRemapping;
}

/* Interrupt remapping. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX5_InterruptRemappingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int interruptRemapping = ExtractBits(cpuInfo[0], 5, 1);

    return (bool)interruptRemapping;
}

/* Memory patrol scrubber. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX6_MemoryPatrolScrubberIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int memoryPatrolScrubber = ExtractBits(cpuInfo[0], 6, 1);

    return (bool)memoryPatrolScrubber;
}

/* DMA protection is in use. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX7_DMAProtectionIsInUseIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int dmaProtectionIsInUse = ExtractBits(cpuInfo[0], 7, 1);

    return (bool)dmaProtectionIsInUse;
}

/* HPET is requested. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX8_HPETIsRequestedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int hpetIsRequested = ExtractBits(cpuInfo[0], 8, 1);

    return (bool)hpetIsRequested;
}

/* Synthetic timers are volatile. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX9_SyntheticTimersAreVolatileIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int syntheticTimersAreVolatile = ExtractBits(cpuInfo[0], 9, 1);

    return (bool)syntheticTimersAreVolatile;
}

/* HV level of current guest (0 if non-nested). */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000006EAX10_13_HVLevelOfCurrentGuest()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 10, 4);

    return reserved;
}

/* Physical destination mode required. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX14_PhysicalDestinationModeRequiredIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int physicalDestinationModeRequired = ExtractBits(cpuInfo[0], 14, 1);

    return (bool)physicalDestinationModeRequired;
}

/* Use VMFUNC for alias map switch. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX15_UseVMFUNCForAliasMapSwitchIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int useVMFUNCForAliasMapSwitch = ExtractBits(cpuInfo[0], 15, 1);

    return (bool)useVMFUNCForAliasMapSwitch;
}

/* Hardware memory zeroing. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX16_HardwareMemoryZeroingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int hardwareMemoryZeroing = ExtractBits(cpuInfo[0], 16, 1);

    return (bool)hardwareMemoryZeroing;
}

/* Unrestricted guest. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX17_UnrestrictedGuestIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int unrestrictedGuest = ExtractBits(cpuInfo[0], 17, 1);

    return (bool)unrestrictedGuest;
}

/* Resource allocation (RDT-A, PQoS-A). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX18_ResourceAllocationIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int resourceAllocation = ExtractBits(cpuInfo[0], 18, 1);

    return (bool)resourceAllocation;
}

/* Resource monitoring (RDT-M, PQoS-M). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX19_ResourceMonitoringIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int resourceMonitoring = ExtractBits(cpuInfo[0], 19, 1);

    return (bool)resourceMonitoring;
}

/* Guest virtual PMU. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX20_GuestVirtualPMUIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int guestVirtualPMU = ExtractBits(cpuInfo[0], 20, 1);

    return (bool)guestVirtualPMU;
}

/* Guest virtual LBR. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX21_GuestVirtualLBRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int guestVirtualLBR = ExtractBits(cpuInfo[0], 21, 1);

    return (bool)guestVirtualLBR;
}

/* Guest virtual IPT. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX22_GuestVirtualIPTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int guestVirtualIPT = ExtractBits(cpuInfo[0], 22, 1);

    return (bool)guestVirtualIPT;
}

/* APIC emulation. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX23_APICEmulationIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int apicEmulation = ExtractBits(cpuInfo[0], 23, 1);

    return (bool)apicEmulation;
}

/* ACPI WDAT table detected and in use by HV. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000006EAX24_ACPIWDATTableDetectedAndInUseByHVIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int apicWDATTableDetectedAndInUseByHV = ExtractBits(cpuInfo[0], 24, 1);

    return (bool)apicWDATTableDetectedAndInUseByHV;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000006EAX25_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 25, 7);

    return reserved;
}

// EBX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000006EBX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    return cpuInfo[1];
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000006ECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    return cpuInfo[2];
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000006EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000006, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x40000007: Reserved for Hypervisors - Hypervisor CPU management features

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000007EAX()
{
    return GetCustom(0x40000007, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000007EBX()
{
    return GetCustom(0x40000007, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000007ECX()
{
    return GetCustom(0x40000007, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000007EDX()
{
    return GetCustom(0x40000007, 0, 3);
}

// EAX
/* StartLogicalProcessor. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000007EAX0_StartLogicalProcessorIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000007, 0);

    unsigned int processorPowerManagement = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)processorPowerManagement;
}

/* CreateRootvirtualProcessor. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000007EAX1_CreateRootVirtualProcessorIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000007, 0);

    unsigned int createRootVirtualProcessor = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)createRootVirtualProcessor;
}

/* PerformanceCounterSync. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000007EAX1_PerformanceCounterSyncIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000007, 0);

    unsigned int performanceCounterSync = ExtractBits(cpuInfo[0], 2, 1);

    return (bool)performanceCounterSync;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000007EAX3_30_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000007, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 3, 28);

    return reserved;
}

/* ReservedIdentityBit. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000007EAX31_ReservedIdentityBitIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000007, 0);

    unsigned int reservedIdentityBit = ExtractBits(cpuInfo[0], 31, 1);

    return (bool)reservedIdentityBit;
}

// EBX
/* ProcessorPowerManagement. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000007EBX0_ProcessorPowerManagementIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000007, 0);

    unsigned int processorPowerManagement = ExtractBits(cpuInfo[1], 0, 1);

    return (bool)processorPowerManagement;
}

/* MwaitIdleStates. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000007EBX1_MwaitIdleStatesIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000007, 0);

    unsigned int mwaitIdleStates = ExtractBits(cpuInfo[1], 1, 1);

    return (bool)mwaitIdleStates;
}

/* LogicalProcessorIdling. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000007EBX2_LogicalProcessorIdlingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000007, 0);

    unsigned int logicalProcessorIdling = ExtractBits(cpuInfo[1], 2, 1);

    return (bool)logicalProcessorIdling;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000007EBX3_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000007, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 3, 29);

    return reserved;
}

// ECX
/* RemapGuestUncached. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000007ECX0_RemapGuestUncachedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000007, 0);

    unsigned int remapGuestUncached = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)remapGuestUncached;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000007ECX1_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000007, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 1, 31);

    return reserved;
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000007EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000007, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x40000008: Reserved for Hypervisors - Hypervisor SVM features

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000008EAX()
{
    return GetCustom(0x40000008, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000008EBX()
{
    return GetCustom(0x40000008, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000008ECX()
{
    return GetCustom(0x40000008, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000008EDX()
{
    return GetCustom(0x40000008, 0, 3);
}

/* SvmSupported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000008EAX0_SvmSupportedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000008, 0);

    unsigned int svmSupportedSupported = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)svmSupportedSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000008EAX1_10_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000008, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 1, 10);

    return reserved;
}

/* MaxPasidSpacePasidCount. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000008EAX11_31_MaxPasidSpacePasidCount()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000008, 0);

    unsigned int maxPasidSpacePasidCount = ExtractBits(cpuInfo[0], 11, 20);

    return maxPasidSpacePasidCount;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000008EBX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000008, 0);

    return cpuInfo[1];
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000008ECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000008, 0);

    return cpuInfo[2];
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000008EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000008, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x40000009: Reserved for Hypervisors - Nested hypervisor feature identification

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000009EAX()
{
    return GetCustom(0x40000009, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000009EBX()
{
    return GetCustom(0x40000009, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000009ECX()
{
    return GetCustom(0x40000009, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000009EDX()
{
    return GetCustom(0x40000009, 0, 3);
}

// EAX
/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX0_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX1_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)reserved;
}

/* AccessSynicRegs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX2_AccessSynicRegsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int accessSynicRegs = ExtractBits(cpuInfo[0], 2, 1);

    return (bool)accessSynicRegs;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX3_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 3, 1);

    return (bool)reserved;
}

/* AccessIntrCtrlRegs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX4_AccessIntrCtrlRegsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int accessIntrCtrlRegs = ExtractBits(cpuInfo[0], 4, 1);

    return (bool)accessIntrCtrlRegs;
}

/* AccessHypercallMsrs. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX5_AccessHypercallMsrsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int accessHypercallMsrs = ExtractBits(cpuInfo[0], 5, 1);

    return (bool)accessHypercallMsrs;
}

/* AccessVpIndex. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX6_AccessVpIndexIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int accessVpIndex = ExtractBits(cpuInfo[0], 6, 1);

    return (bool)accessVpIndex;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX7_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 7, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX8_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 8, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX9_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 9, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX10_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 10, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX11_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 11, 1);

    return (bool)reserved;
}

/* AccessReenlightenmentControls. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX12_AccessReenlightenmentControlsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int accessReenlightenmentControls = ExtractBits(cpuInfo[0], 12, 1);

    return (bool)accessReenlightenmentControls;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX13_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 13, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX14_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 14, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX15_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 15, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 16, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX17_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 17, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX18_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 18, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX19_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 19, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX20_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 20, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX21_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 21, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX22_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 22, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX23_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 23, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 24, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 25, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 26, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 27, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 28, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 29, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 30, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EAX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 31, 1);

    return (bool)reserved;
}

// EBX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000009EBX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    return cpuInfo[1];
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4000009ECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    return cpuInfo[2];
}

//EDX
/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX0_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX1_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX2_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 2, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX3_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 3, 1);

    return (bool)reserved;
}

/* XmmRegistersForFastHypercallAvailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX4_XmmRegistersForFastHypercallAvailableIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int xmmRegistersForFastHypercallAvailable = ExtractBits(cpuInfo[3], 4, 1);

    return (bool)xmmRegistersForFastHypercallAvailable;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX5_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 5, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX6_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 6, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX7_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 7, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX8_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 8, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX9_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 9, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX10_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 10, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX11_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 11, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX12_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 12, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX13_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 13, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX14_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 14, 1);

    return (bool)reserved;
}

/* FastHypercallOutputAvailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX15_FastHypercallOutputAvailableIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int fastHypercallOutputAvailable = ExtractBits(cpuInfo[0], 15, 1);

    return (bool)fastHypercallOutputAvailable;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 16, 1);

    return (bool)reserved;
}

/* SintPollingModeAvailable. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX17_SintPollingModeAvailableIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int sintPollingModeAvailable = ExtractBits(cpuInfo[3], 17, 1);

    return (bool)sintPollingModeAvailable;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX18_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 18, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX19_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 19, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX20_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 20, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX21_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 21, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX22_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 22, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX23_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 23, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX24_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 24, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX25_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 25, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX26_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 26, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX27_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 27, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX28_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 28, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX29_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 29, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX30_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 30, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX40000009EDX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000009, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 31, 1);

    return (bool)reserved;
}

#pragma endregion

#pragma region EAX=0x4000000A: Reserved for Hypervisors - Hypervisor nested virtualization features

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000AEAX()
{
    return GetCustom(0x4000000A, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000AEBX()
{
    return GetCustom(0x4000000A, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000AECX()
{
    return GetCustom(0x4000000A, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000AEDX()
{
    return GetCustom(0x4000000A, 0, 3);
}

// EAX
/* Enlightened VMCS version (low). */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000AEAX0_7_EnlightenedVMCSVersionLow()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    unsigned int enlightenedVMCSVersionLow = ExtractBits(cpuInfo[0], 0, 8);

    return enlightenedVMCSVersionLow;
}

/* Enlightened VMCS version (high). */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000AEAX8_15_EnlightenedVMCSVersionHigh()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    unsigned int enlightenedVMCSVersionHigh = ExtractBits(cpuInfo[0], 8, 8);

    return enlightenedVMCSVersionHigh;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX4000000CEAX16_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[0], 16, 1);

    return (bool)reservedSupported;
}

/* Direct virtual flush hypercalls supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX4000000CEAX17_DirectVirtualFlushHypercallsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    unsigned int directVirtualFlushHypercallsSupported = ExtractBits(cpuInfo[0], 17, 1);

    return (bool)directVirtualFlushHypercallsSupported;
}

/* HvFlushGuestPhysicalAddress {Space,List} hypercalls supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX4000000CEAX18_HvFlushGuestPhysicalAddressHypercallsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    unsigned int hvFlushGuestPhysicalAddressHypercallsSupported = ExtractBits(cpuInfo[0], 18, 1);

    return (bool)hvFlushGuestPhysicalAddressHypercallsSupported;
}

/* Enlightened MSR bitmap supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX4000000CEAX19_EnlightenedMSRBitmapIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    unsigned int enlightenedMSRBitmapSupported = ExtractBits(cpuInfo[0], 19, 1);

    return (bool)enlightenedMSRBitmapSupported;
}

/* Page fault class virtualization exception combining supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX4000000CEAX20_PageFaultClassVirtualizationExceptionCombiningIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    unsigned int pageFaultClassVirtualizationExceptionCombiningSupported = ExtractBits(cpuInfo[0], 20, 1);

    return (bool)pageFaultClassVirtualizationExceptionCombiningSupported;
}

/* Non-zero VMCS.GuestIa32DebugCtl (0x00002802) supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX4000000CEAX21_NonZeroVMCSGuestIa32DebugCtlIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    unsigned int nonZeroVMCSGuestIa32DebugCtlSupported = ExtractBits(cpuInfo[0], 21, 1);

    return (bool)nonZeroVMCSGuestIa32DebugCtlSupported;
}

/* AMD platform enlightened TLB. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX4000000CEAX22_AMDPlatformEnlightenedTLBIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    unsigned int amdPlatformEnlightenedTLBSupported = ExtractBits(cpuInfo[0], 22, 1);

    return (bool)amdPlatformEnlightenedTLBSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000AEAX23_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 23, 9);

    return reserved;
}

// EBX
/* {Guest,Host} PerfGlobalCtrl fields in enlightened VMCS. */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000CEBX0_PerfGlobalCtrlFieldsInEnlightenedVMCS()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    unsigned int perfGlobalCtrlFieldsInEnlightenedVMCS = ExtractBits(cpuInfo[1], 0, 1);

    return perfGlobalCtrlFieldsInEnlightenedVMCS;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000AEBX1_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 1, 31);

    return reserved;
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000AECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    return cpuInfo[2];
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4000000AEDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000A, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x4000000B: Reserved for Hypervisors - Unknown/Undocumented

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000BEAX()
{
    return GetCustom(0x4000000B, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000BEBX()
{
    return GetCustom(0x4000000B, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000BECX()
{
    return GetCustom(0x4000000B, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000BEDX()
{
    return GetCustom(0x4000000B, 0, 3);
}

#pragma endregion

#pragma region EAX=0x4000000C: Reserved for Hypervisors - Isolation configuration

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000CEAX()
{
    return GetCustom(0x4000000C, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000CEBX()
{
    return GetCustom(0x4000000C, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000CECX()
{
    return GetCustom(0x4000000C, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000CEDX()
{
    return GetCustom(0x4000000C, 0, 3);
}

// EAX
/* PV present. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX4000000CEAX0_PVPresentIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000C, 0);

    unsigned int pvPresent = ExtractBits(cpuInfo[0], 31, 1);

    return (bool)pvPresent;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000CEAX1_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000C, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 1, 31);

    return reserved;
}

// EBX
/* Isolation type (0=none, 1=VBS, 2=SNP, 3=TDX). */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000CEBX0_3_IsolationType()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000C, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 0, 4);

    return reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000CEBX4_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000C, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 4, 1);

    return reserved;
}

/* Shared GPA boundary active. */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000CEBX5_SharedGPABoundaryActive()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000C, 0);

    unsigned int sharedGPABoundaryActive = ExtractBits(cpuInfo[1], 5, 1);

    return sharedGPABoundaryActive;
}

/* Shared GPA boundary bits. */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000CEBX5_SharedGPABoundaryBits()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000C, 0);

    unsigned int sharedGPABoundaryBits = ExtractBits(cpuInfo[1], 6, 6);

    return sharedGPABoundaryBits;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000CEBX12_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000C, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 12, 20);

    return reserved;
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX400000CECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000C, 0);

    return cpuInfo[2];
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4000000CEDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000C, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x4000000D-EAX=0x4000000F: Reserved

// TODO: use custom method

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000DEAX()
{
    return GetCustom(0x4000000D, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000DEBX()
{
    return GetCustom(0x4000000D, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000DECX()
{
    return GetCustom(0x4000000D, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000DEDX()
{
    return GetCustom(0x4000000D, 0, 3);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000EEAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000E, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000EEBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000E, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000EECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000E, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000EEDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000E, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000FEAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000F, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000FEBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000F, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000FECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000F, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4000000FEDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4000000F, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

#pragma endregion

#pragma region EAX=0x40000010: Reserved for Hypervisors - Frequency

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000010EAX()
{
    return GetCustom(0x40000010, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000010EBX()
{
    return GetCustom(0x40000010, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000010ECX()
{
    return GetCustom(0x40000010, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000010EDX()
{
    return GetCustom(0x40000010, 0, 3);
}

// EAX
/* Virtual TSC frequency in kHz. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000010EAX0_31_VirtualTSCFrequencyInKHz()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000010, 0);

    return cpuInfo[0];
}

// EBX
/* Virtual bus frequency in kHz (local APIC timer). */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000010EBX0_31_VirtualBusBrequencyInKHz()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000010, 0);

    return cpuInfo[1];
}

// ECX
/* Reserved (VMware: non-zero values have been observed). */
extern "C" __declspec(dllexport) int __cdecl GetEAX4000010ECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000010, 0);

    return cpuInfo[2];
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX40000010EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x40000010, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x40000011-EAX=0x40000017: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x40000080: SYNDBG vendor plus max (deprecated) / unknown/undocumented

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000080EAX()
{
    return GetCustom(0x40000080, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000080EBX()
{
    return GetCustom(0x40000080, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000080ECX()
{
    return GetCustom(0x40000080, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000080EDX()
{
    return GetCustom(0x40000080, 0, 3);
}

#pragma endregion

#pragma region EAX=0x40000081: SYNDBG interface (deprecated) / undocumented/Virtual Stack Interface

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000081EAX()
{
    return GetCustom(0x40000081, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000081EBX()
{
    return GetCustom(0x40000081, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000081ECX()
{
    return GetCustom(0x40000081, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000081EDX()
{
    return GetCustom(0x40000081, 0, 3);
}

#pragma endregion

#pragma region EAX=0x40000082: SYNDBG platform capabilities (deprecated) / undocumented/Virtual Stack Properties

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000082EAX()
{
    return GetCustom(0x40000082, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000082EBX()
{
    return GetCustom(0x40000082, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000082ECX()
{
    return GetCustom(0x40000082, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX40000082EDX()
{
    return GetCustom(0x40000082, 0, 3);
}

#pragma endregion

#pragma region EAX=0x40000083-EAX=0x40000087: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x4C780000: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x4C780001: Get supervisor information - Linux flags

// TODO: use custom method
// ECX = 0, Subleaf 0
extern "C" __declspec(dllexport) char* __cdecl GetEAX4C780001EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4C780001EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4C780001ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4C780001EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

// EAX
/* Word 3. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4C780001EAX0_31_Word3()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 0);

    return cpuInfo[0];
}

// EBX
/* Word 7. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4C780001EBX0_31_Word7()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 0);

    return cpuInfo[1];
}

// ECX
/* Word 8. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4C780001ECX0_31_Word8()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 0);

    return cpuInfo[2];
}

// EDX
/* Word 11. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4C780001EDX0_31_Word11()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 0);

    return cpuInfo[3];
}

// ECX = 1, subleaf 1
extern "C" __declspec(dllexport) char* __cdecl GetEAX4C780001ECX1EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 1);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4C780001ECX1EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 1);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4C780001ECX1ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 1);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4C780001ECX1EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 1);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

// EAX
/* Word 17. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4C780001ECX1EAX0_31_Word17()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 1);

    return cpuInfo[0];
}

// EBX
/* Word 21. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4C780001ECX1EBX0_31_Word21()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 1);

    return cpuInfo[1];
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4C780001ECX1ECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 1);

    return cpuInfo[2];
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4C780001ECX1EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780001, 1);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x4C780002: Get supervisor information - Linux bugs

// TODO: use custom method
extern "C" __declspec(dllexport) char* __cdecl GetEAX4C780002EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780002, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4C780002EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780002, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4C780002ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780002, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX4C780002EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780002, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

// EAX
/* Word 0. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4C780002EAX0_31_Word0()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780002, 0);

    return cpuInfo[0];
}

// EBX
/* Word 1. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4C780002EBX0_31_Word1()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780002, 0);

    return cpuInfo[1];
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4C780002ECX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780002, 0);

    return cpuInfo[2];
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX4C780002EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x4C780002, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x4C780003-EAX=0x4C780007: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x63634520-EAX=0x63634522: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x63634523: Config Leaves - Rise mP6 - Config

extern "C" __declspec(dllexport) char* __cdecl GetEAX63634523EAX()
{
    return GetCustom(0x63634523, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX63634523EBX()
{
    return GetCustom(0x63634523, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX63634523ECX()
{
    return GetCustom(0x63634523, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX63634523EDX()
{
    return GetCustom(0x63634523, 0, 3);
}

#pragma endregion

#pragma region EAX=0x63634524-EAX=0x63634529: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x6363452A: Config Leaves - Rise mP6 - Config

extern "C" __declspec(dllexport) char* __cdecl GetEAX6363452AEAX()
{
    return GetCustom(0x6363452A, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX6363452AEBX()
{
    return GetCustom(0x6363452A, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX6363452AECX()
{
    return GetCustom(0x6363452A, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX6363452AEDX()
{
    return GetCustom(0x6363452A, 0, 3);
}

#pragma endregion

#pragma region EAX=0x6363452B-EAX=0x6363452F: Reserved

// TODO:

#pragma endregion

// TODO: use custom method
#pragma region EAX=0x80000000: Highest Extended Function Implemented

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000000EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000000, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000000EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000000, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000000ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000000, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000000EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000000, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000000EAX_HighestExtendedFunctionImplemented()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000000, 0);

    return cpuInfo[0];
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000000EAXHightestFunctionParameter()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000000, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000000EBXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0x80000000);

    char vendor[5];
    memcpy(vendor, &cpuInfo[1], 4); // EBX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000000ECXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0x80000000);

    char vendor[5];
    memcpy(vendor, &cpuInfo[2], 4); // ECX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000000EDXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    __cpuid(cpuInfo, 0x80000000);

    char vendor[5];
    memcpy(vendor, &cpuInfo[3], 4); // EDX
    vendor[4] = '\0';

    char* result = (char*)malloc(5);
    if (result) {
        strcpy_s(result, 5, vendor);
    }

    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000000EBXEDXECXCpuVendor()
{
    int cpuInfo[4] = { 0 };

    // Call CPUID with EAX = 0 to get vendor string information
    __cpuid(cpuInfo, 0x80000000);

    // The vendor string is stored across EBX, EDX, and ECX in that order
    // EBX (4 bytes) + EDX (4 bytes) + ECX (4 bytes) = 12 bytes
    char vendor[13];
    memcpy(vendor, &cpuInfo[1], 4); // EBX
    memcpy(vendor + 4, &cpuInfo[3], 4); // EDX
    memcpy(vendor + 8, &cpuInfo[2], 4); // ECX
    vendor[12] = '\0'; // Null-terminate the string

    char* result = (char*)malloc(13);
    if (result) {
        strcpy_s(result, 13, vendor);
    }

    return result;
}

#pragma endregion

#pragma region EAX=0x80000001: Extended Processor Info and Feature Bits

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000001EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000001EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000001ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000001EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EAX0_3_SteppingId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int steppingId = ExtractBits(cpuInfo[0], 0, 4);

    return steppingId;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EAX4_7_ModelId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int modelId = ExtractBits(cpuInfo[0], 4, 4);

    return modelId;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EAX8_11_FamilyId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int familyId = ExtractBits(cpuInfo[0], 8, 4);

    return familyId;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EAX12_13_ProcessorType()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int processorType = ExtractBits(cpuInfo[0], 12, 2);

    return processorType;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EAX14_15_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int reserved14_15 = ExtractBits(cpuInfo[0], 14, 2);

    return reserved14_15;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EAX16_19_ExtendedModelId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int extendedModelId = ExtractBits(cpuInfo[0], 16, 4);

    return extendedModelId;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EAX16_19_ExtendedModelIdLeftShifted()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int extendedModelId = ExtractBits(cpuInfo[0], 16, 4);
    unsigned int familyId = ExtractBits(cpuInfo[0], 8, 4);
    //unsigned int extendedModelIdLeftShifted = 0;
    //if (familyId == 0x6 || familyId == 0xF)
    //{
    unsigned int extendedModelIdLeftShifted = extendedModelId << 4;
    //}

    return extendedModelIdLeftShifted;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EAX_CalculatedProcessorModel()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int extendedModelId = ExtractBits(cpuInfo[0], 16, 4);
    unsigned int extendedModelIdLeftShifted = extendedModelId << 4;
    unsigned int modelId = ExtractBits(cpuInfo[0], 4, 4);
    //if (familyId == 0x6 || familyId == 0xF)
    //{
    unsigned int processorModel = modelId + extendedModelIdLeftShifted;
    //}
    return processorModel;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EAX20_27_ExtendedFamilyId()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int extendedFamilyId = ExtractBits(cpuInfo[0], 20, 8);

    return extendedFamilyId;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EAX28_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int reserved28_31 = ExtractBits(cpuInfo[0], 28, 4);

    return reserved28_31;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EBX0_7_BrandIndex()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int brandIndex = ExtractBits(cpuInfo[1], 0, 8);

    return brandIndex;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EBX8_15_CLFLUSHLineSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int clflushLineSize = ExtractBits(cpuInfo[1], 8, 8);

    return clflushLineSize;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EBX16_23_MaxNumAddrIdsLogProcsInPhyPckg()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int maxNumAddrIdsLogProcsInPhyPckg = ExtractBits(cpuInfo[1], 16, 8);

    return maxNumAddrIdsLogProcsInPhyPckg;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000001EBX24_31_LocalAPICID()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int localAPICID = ExtractBits(cpuInfo[1], 24, 8);

    return localAPICID;
}

// ECX feature bits
/* LAHF_LM - LAHF/SAHF in long mode. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX0_LAHF_LMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int lahf_lmSupported = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)lahf_lmSupported;
}

/* CMP_LEGACY - Hyperthreading not valid. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX1_CMP_LEGACYIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int cmp_legacySupported = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)cmp_legacySupported;
}

/* SVM - Secure Virtual Machine. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX2_SVMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int svmSupported = ExtractBits(cpuInfo[2], 2, 1);

    return (bool)svmSupported;
}

/* EXTAPIC - Extended APIC space. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX3_EXTAPICIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int extapicSupported = ExtractBits(cpuInfo[2], 3, 1);

    return (bool)extapicSupported;
}

/* CR8_LEGACY - CR8 in 32-bit mode. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX4_CR8_LEGACYIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int cr8_legacySupported = ExtractBits(cpuInfo[2], 4, 1);

    return (bool)cr8_legacySupported;
}

/* ABM/LZCNT - Advanced bit manipulation (LZCNT and POPCNT). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX5_ABMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int abmSupported = ExtractBits(cpuInfo[2], 5, 1);

    return (bool)abmSupported;
}

/* SSE4A - SSE4a. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX6_SSE4AIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int sse4aSupported = ExtractBits(cpuInfo[2], 6, 1);

    return (bool)sse4aSupported;
}

/* MISALIGNSSE - Misaligned SSE mode. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX7_MISALIGNSSEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int misalignsseSupported = ExtractBits(cpuInfo[2], 7, 1);

    return (bool)misalignsseSupported;
}

/* 3DNOWPREFETCH - PREFETCH and PREFETCHW instructions. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX8_3DNOWPREFETCHIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int _3dnowprefetchSupported = ExtractBits(cpuInfo[2], 8, 1);

    return (bool)_3dnowprefetchSupported;
}

/* OSVW - OS Visible Workaround. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX9_OSvwIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int osvwSupported = ExtractBits(cpuInfo[2], 9, 1);

    return (bool)osvwSupported;
}

/* IBS - Instruction Based Sampling. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX10_IbsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int ibsSupported = ExtractBits(cpuInfo[2], 10, 1);

    return (bool)ibsSupported;
}

/* XOP - XOP instruction set. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX11_XOPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int xopSupported = ExtractBits(cpuInfo[2], 11, 1);

    return (bool)xopSupported;
}

/* SKINIT - SKINIT and STGI instructions. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX12_SKINITIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int skinitSupported = ExtractBits(cpuInfo[2], 12, 1);

    return (bool)skinitSupported;
}

/* WDT - Watchdog timer. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX13_WDTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int wdtSupported = ExtractBits(cpuInfo[2], 13, 1);

    return (bool)wdtSupported;
}

/* TBM0 - TBM0 instruction support. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX14_TBM0IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int tbm0Supported = ExtractBits(cpuInfo[2], 14, 1);

    return (bool)tbm0Supported;
}

/* LWP - Lightweight Profiling. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX15_LWPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int lwpSupported = ExtractBits(cpuInfo[2], 15, 1);

    return (bool)lwpSupported;
}

/* FMA4 - 4-operand fused multiply-add instructions. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX16_FMA4IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int fma4Supported = ExtractBits(cpuInfo[2], 16, 1);

    return (bool)fma4Supported;
}

/* TCE - Translation Cache Extension. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX17_TCEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int tceSupported = ExtractBits(cpuInfo[2], 17, 1);

    return (bool)tceSupported;
}

/* CVT16 - XOP-prefix forms of the FP16-FP32 conversion instructions VCVTPS2PH and VCVTPH2PS. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX18_CVT16IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int cvt16Supported = ExtractBits(cpuInfo[2], 18, 1);

    return (bool)cvt16Supported;
}

/* NODEID_MSR - NodeID MSR (C001_100C). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX19_NODEID_MSRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int nodeid_msrSupported = ExtractBits(cpuInfo[2], 19, 1);

    return (bool)nodeid_msrSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX20_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 20, 1);

    return (bool)reservedSupported;
}

/* TBM - Trailing Bit Manipulation. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX21_TBMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int tbmSupported = ExtractBits(cpuInfo[2], 21, 1);

    return (bool)tbmSupported;
}

/* TOPOEXT - Topology Extensions (CPUID leaves 80000001D and 80000001E). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX22_TOPOEXTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int topoextSupported = ExtractBits(cpuInfo[2], 22, 1);

    return (bool)topoextSupported;
}

/* PERFCTR_CORE - Core performance counter extensions.*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX23_PERFCTR_COREIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int perfctr_coreSupported = ExtractBits(cpuInfo[2], 23, 1);

    return (bool)perfctr_coreSupported;
}

/* PERFCTR_NB - Northbridge performance counter extensions. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX24_PERFCTR_NBIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int perfctr_nbSupported = ExtractBits(cpuInfo[2], 24, 1);

    return (bool)perfctr_nbSupported;
}

/* StreamPerfMon - Streaming performance monitor architecture. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX25_StreamPerfMonIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int streamPerfMonSupported = ExtractBits(cpuInfo[2], 25, 1);

    return (bool)streamPerfMonSupported;
}

/* DBX - Data breakpoint extensions. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX26_DBXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int dbxSupported = ExtractBits(cpuInfo[2], 26, 1);

    return (bool)dbxSupported;
}

/* PERFTSC - Performance timestamp counter (PTSC). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX27_PERFTSCIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int perftscSupported = ExtractBits(cpuInfo[2], 27, 1);

    return (bool)perftscSupported;
}

/* PCX_L2i/PCX_L3 - AMD Fam 15h/16h (Jaguar/Puma): L2I perf counter extensions AMD Fam >=17h (Zen): L3 perf counter extensions. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX28_PCX_L2_L3_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int pcx_l2_l3Supported = ExtractBits(cpuInfo[2], 28, 1);

    return (bool)pcx_l2_l3Supported;
}

/* MONITORX - MONITORX and MWAITX instructions. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX29_MONITORXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int monitorxSupported = ExtractBits(cpuInfo[2], 29, 1);

    return (bool)monitorxSupported;
}

/* ADDR_MASK_EXT - Address mask extension to 32 bits for instruction breakpoints. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX30_ADDR_MASK_EXTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int addr_mask_extSupported = ExtractBits(cpuInfo[2], 30, 1);

    return (bool)addr_mask_extSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001ECX31_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[2], 31, 1);

    return (bool)reservedSupported;
}

// EDX feature bits
/* Onboard x87 FPU - (FPU). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX0_FPUIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int fpuSupported = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)fpuSupported;
}

/* Virtual mode extensions (VIF) - (VME). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX1_VMEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int vmeSupported = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)vmeSupported;
}

/* Debugging extensions (CR4 bit 3) - (DE).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX2_DEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int deSupported = ExtractBits(cpuInfo[3], 2, 1);

    return (bool)deSupported;
}

/* Page Size Extension - (PSE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX3_PSEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int pseSupported = ExtractBits(cpuInfo[3], 3, 1);

    return (bool)pseSupported;
}

/* Time Stamp Counter - (TSC). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX4_TSCIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int tscSupported = ExtractBits(cpuInfo[3], 4, 1);

    return (bool)tscSupported;
}

/* Model-specific registers - (MSR). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX5_MSRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int msrSupported = ExtractBits(cpuInfo[3], 5, 1);

    return (bool)msrSupported;
}

/* Physical Address Extension - (PAE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX6_PAEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int paeSupported = ExtractBits(cpuInfo[3], 6, 1);

    return (bool)paeSupported;
}

/* Machine Check Exception - (MCE).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX7_MCEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int mceSupported = ExtractBits(cpuInfo[3], 7, 1);

    return (bool)mceSupported;
}

/* CMPXCHG8B (compare-and-swap) instruction - (CX8). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX8_CX8IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int cx8Supported = ExtractBits(cpuInfo[3], 8, 1);

    return (bool)cx8Supported;
}

/* Onboard Advanced Programmable Interrupt Controller - (APIC). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX9_APICIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int apicSupported = ExtractBits(cpuInfo[3], 9, 1);

    return (bool)apicSupported;
}

/* SYSCALL - SYSCALL/SYSRET, K6 only. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX10_SYSCALL_K6IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int syscall_k6Supported = ExtractBits(cpuInfo[3], 10, 1);

    return (bool)syscall_k6Supported;
}

/* SYSCALL - SYSCALL and SYSRET instructions. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX11_SYSCALLIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int syscallSupported = ExtractBits(cpuInfo[3], 11, 1);

    return (bool)syscallSupported;
}

/* Memory Type Range Registers - (MTRR).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX12_MTRRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int mtrrSupported = ExtractBits(cpuInfo[3], 12, 1);

    return (bool)mtrrSupported;
}

/* Page Global Enable bit in CR4 - (PGE). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX13_PGEIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int pgeSupported = ExtractBits(cpuInfo[3], 13, 1);

    return (bool)pgeSupported;
}

/* Machine Check Architecture - (MCA).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX14_MCAIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int mcaSupported = ExtractBits(cpuInfo[3], 14, 1);

    return (bool)mcaSupported;
}

/* Conditional move: CMOV and FCMOV instructions - (CMOV). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX15_CMOVIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int cmovSupported = ExtractBits(cpuInfo[3], 15, 1);

    return (bool)cmovSupported;
}

/* Page Attribute Table - (PAT).*/
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX16_PATIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int patSupported = ExtractBits(cpuInfo[3], 16, 1);

    return (bool)patSupported;
}

/* 36-bit Page Size Extension - (PSE-36). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX17_PSE36IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int pse36Supported = ExtractBits(cpuInfo[3], 17, 1);

    return (bool)pse36Supported;
}

/* ECC - Processor supports ECC; K7 only. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX18_ECC_K7IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int ecc_k7Supported = ExtractBits(cpuInfo[3], 18, 1);

    return (bool)ecc_k7Supported;
}

/* ECC - "Athlon MP" / "Sempron" CPU brand identification. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX19_ECCIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int eccSupported = ExtractBits(cpuInfo[3], 19, 1);

    return (bool)eccSupported;
}

/* NX bit (page-table no-execute bit) - (NX). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX20_NXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int nxSupported = ExtractBits(cpuInfo[3], 20, 1);

    return (bool)nxSupported;
}

/* SEM - Secure Execution Mode. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX21_SEMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int semSupported = ExtractBits(cpuInfo[3], 21, 1);

    return (bool)semSupported;
}

/* MMXEXT - Extended MMX (non-XMM subset of SSE1). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX22_MMXEXTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int mmxextSupported = ExtractBits(cpuInfo[3], 22, 1);

    return (bool)mmxextSupported;
}

/* MMX instructions - (MMX). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX23_MMXIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int mmxSupported = ExtractBits(cpuInfo[3], 23, 1);

    return (bool)mmxSupported;
}

/* FXSAVE, FXRSTOR instructions, CR4 bit 9 - (FXSR). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX24_FXSRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int fxsrSupported = ExtractBits(cpuInfo[3], 24, 1);

    return (bool)fxsrSupported;
}

/* FXSR_OPT - FXSAVE/FXRSTOR optimizations. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX25_FXSR_OPTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int fxsr_optSupported = ExtractBits(cpuInfo[3], 25, 1);

    return (bool)fxsr_optSupported;
}

/* PDPE1GB - Gibibyte pages. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX26_PDPE1GBIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int pdpe1gbSupported = ExtractBits(cpuInfo[3], 26, 1);

    return (bool)pdpe1gbSupported;
}

/* RDTSCP - RDTSCP instruction. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX27_RDTSCPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int rdtscpSupported = ExtractBits(cpuInfo[3], 27, 1);

    return (bool)rdtscpSupported;
}

/* REX32 - REX prefix available in 32-bit mode; early K8 only. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX28_REX32IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int rex32Supported = ExtractBits(cpuInfo[3], 28, 1);

    return (bool)rex32Supported;
}

/* LM - Long mode (x86-64). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX29_LMIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int lmSupported = ExtractBits(cpuInfo[3], 29, 1);

    return (bool)lmSupported;
}

/* 3DNOWEXT - Extended 3DNow!. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX30_3DNOWEXTIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int threednowextSupported = ExtractBits(cpuInfo[3], 30, 1);

    return (bool)threednowextSupported;
}

/* 3DNOW - 3DNow!. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000001EDX31_3DNOWIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000001, 0);

    unsigned int threednowSupported = ExtractBits(cpuInfo[3], 31, 1);

    return (bool)threednowSupported;
}

#pragma endregion

#pragma region EAX=0x80000002-0x80000004: Processor Brand String

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000002EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000002, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000002EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000002, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000002ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000002, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000002EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000002, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000003EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000003, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000003EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000003, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000003ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000003, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000003EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000003, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000004EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000004, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000004EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000004, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000004ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000004, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000004EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000004, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec (dllexport) char* __cdecl GetEAX80000002_3_4EAXEBXECXEDXProcessorBrandString()
{
    
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000002, 0);
    unsigned int regs[12]{};
    char processorBrandString[sizeof(regs) + 1];
    regs[0] = cpuInfo[0];
    regs[1] = cpuInfo[1];
    regs[2] = cpuInfo[2];
    regs[3] = cpuInfo[3];

    __cpuidex(cpuInfo, 0x80000003, 0);
    regs[4] = cpuInfo[0];
    regs[5] = cpuInfo[1];
    regs[6] = cpuInfo[2];
    regs[7] = cpuInfo[3];

    __cpuidex(cpuInfo, 0x80000004, 0);
    regs[8] = cpuInfo[0];
    regs[9] = cpuInfo[1];
    regs[10] = cpuInfo[2];
    regs[11] = cpuInfo[3];

    //__cpuidex(cpuInfo, 0x80000000, 0);
    //int pbsFeatureAvailable = cpuInfo[0];

	// TODO: Check if the processor supports the brand string before copying it
    //if (pbsFeatureAvailable >= 0x80000004)
    //{
        memcpy(processorBrandString, regs, sizeof(regs));
        processorBrandString[sizeof(regs)] = '\0';
    //}

    char* result = (char*)malloc(sizeof(processorBrandString));
    if (result) {
        strcpy_s(result, sizeof(processorBrandString), processorBrandString);
    }
    return result;
}

#pragma endregion

#pragma region EAX=0x80000005: L1 Cache and TLB Identifiers

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000005EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000005EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000005ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000005EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

/* L1 Cache/TLB information in EAX,EBX,ECX,EDX. */
/* Number of instruction TLB entries. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005EAX0_7_NumberOfInstructionTLBEntries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int numberOfInstructionTLBEntries = ExtractBits(cpuInfo[0], 0, 8);

    return numberOfInstructionTLBEntries;
}

/* Instruction TLB associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005EAX8_15_InstructionTLBAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int instructionTLBAssociativity = ExtractBits(cpuInfo[0], 8, 8);

    return instructionTLBAssociativity;
}

/* Number of data TLB entries. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005EAX16_23_DataTLBEntries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int dataTLBEntries = ExtractBits(cpuInfo[0], 16, 8);

    return dataTLBEntries;
}

/* Data TLB associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005EAX24_31_DataTLBAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int dataTLBAssociativity = ExtractBits(cpuInfo[0], 24, 8);

    return dataTLBAssociativity;
}

/* Number of instruction TLB entries. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005EBX0_7_NumberOfInstructionTLBEntries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int numberOfInstructionTLBEntries = ExtractBits(cpuInfo[1], 0, 8);

    return numberOfInstructionTLBEntries;
}

/* Instruction TLB associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005EBX8_15_InstructionTLBAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int instructionTLBAssociativity = ExtractBits(cpuInfo[1], 8, 8);

    return instructionTLBAssociativity;
}

/* Number of data TLB entries. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005EBX16_23_DataTLBEntries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int dataTLBEntries = ExtractBits(cpuInfo[1], 16, 8);

    return dataTLBEntries;
}

/* Data TLB associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005EBX24_31_DataTLBAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int dataTLBAssociativity = ExtractBits(cpuInfo[1], 24, 8);

    return dataTLBAssociativity;
}

/* Cache line size in bytes. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005ECX0_7_CacheLineSizeInBytes()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int cacheLineSizeInBytes = ExtractBits(cpuInfo[2], 0, 8);

    return cacheLineSizeInBytes;
}

/* Number of cache lines per tag. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005ECX8_15_NumberOfCacheLinesPerTag()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int numberOfCacheLinesPerTag = ExtractBits(cpuInfo[2], 8, 8);

    return numberOfCacheLinesPerTag;
}

/* Cache associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005ECX16_23_CacheAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int cacheAssociativity = ExtractBits(cpuInfo[2], 16, 8);

    return cacheAssociativity;
}

/* Cache size in kibibytes. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005ECX24_31_CacheSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int cacheSize = ExtractBits(cpuInfo[2], 24, 8);

    return cacheSize;
}

/* Cache line size in bytes. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005EDX0_7_CacheLineSizeInBytes()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int cacheLineSizeInBytes = ExtractBits(cpuInfo[3], 0, 8);

    return cacheLineSizeInBytes;
}

/* Number of cache lines per tag. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005EDX8_15_NumberOfCacheLinesPerTag()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int numberOfCacheLinesPerTag = ExtractBits(cpuInfo[3], 8, 8);

    return numberOfCacheLinesPerTag;
}

/* Cache associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005EDX16_23_CacheAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int cacheAssociativity = ExtractBits(cpuInfo[3], 16, 8);

    return cacheAssociativity;
}

/* Cache size in kibibytes. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000005EDX24_31_CacheSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000005, 0);

    unsigned int cacheSize = ExtractBits(cpuInfo[3], 24, 8);

    return cacheSize;
}
#pragma endregion

#pragma region EAX=0x80000006: Extended L2 Cache Features

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000006EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000006EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000006ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000006EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

// Generic
/* Code TLB entries – if leaf 8000_0021h.EAX[14]=1, then multiply by 32. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EAX0_11_CodeTableEntries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int codeTableEntries = ExtractBits(cpuInfo[0], 0, 12);

    return codeTableEntries;
}

/* Code TLB associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EAX12_15_CodeTableAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int codeTableAssociativity = ExtractBits(cpuInfo[0], 12, 4);

    return codeTableAssociativity;
}

/* Data TLB entries – if leaf 8000_0021h.EAX[14]=1, then multiply by 32. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EAX16_27_DataTableEntries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int dataTableEntries = ExtractBits(cpuInfo[0], 16, 12);

    return dataTableEntries;
}

/* Data TLB associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EAX28_31_DataTableAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int dataTableAssociativity = ExtractBits(cpuInfo[0], 28, 4);

    return dataTableAssociativity;
}

/* Code TLB entries – if leaf 8000_0021h.EAX[14]=1, then multiply by 32. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EBX0_11_CodeTableEntries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int codeTableEntries = ExtractBits(cpuInfo[1], 0, 12);

    return codeTableEntries;
}

/* Code TLB associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EBX12_15_CodeTableAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int codeTableAssociativity = ExtractBits(cpuInfo[1], 12, 4);

    return codeTableAssociativity;
}

/* Data TLB entries – if leaf 8000_0021h.EAX[14]=1, then multiply by 32. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EBX16_27_DataTableEntries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int dataTableEntries = ExtractBits(cpuInfo[1], 16, 12);

    return dataTableEntries;
}

/* Data TLB associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EBX28_31_DataTableAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int dataTableAssociativity = ExtractBits(cpuInfo[1], 28, 4);

    return dataTableAssociativity;
}

/* Unified L2 cache line size in bytes. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006ECX0_7_UnifiedL2CacheLineSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int unifiedL2CacheLineSize = ExtractBits(cpuInfo[2], 0, 8);

    return unifiedL2CacheLineSize;
}

/* Unified L2 cache lines per tag. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006ECX8_11_UnifiedL2CacheLinesPerTag()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int unifiedL2CacheLinesPerTag = ExtractBits(cpuInfo[2], 8, 4);

    return unifiedL2CacheLinesPerTag;
}

/* Unified L2 cache associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006ECX12_15_UnifiedL2CacheAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int unifiedL2CacheAssociativity = ExtractBits(cpuInfo[2], 12, 4);

    return unifiedL2CacheAssociativity;
}

/* Unified L2 cache size in KBs. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006ECX16_31_UnifiedL2CacheSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int unifiedL2CacheSize = ExtractBits(cpuInfo[2], 16, 16);

    return unifiedL2CacheSize;
}

/* Unified L3 cache line size in bytes. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EDX0_7_UnifiedL3CacheLineSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int unifiedL3CacheLineSize = ExtractBits(cpuInfo[3], 0, 8);

    return unifiedL3CacheLineSize;
}

/* Unified L3 cache lines per tag. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EDX8_11_UnifiedL3CacheLinesPerTag()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int unifiedL3CacheLinesPerTag = ExtractBits(cpuInfo[3], 8, 4);

    return unifiedL3CacheLinesPerTag;
}

/* Unified L3 cache associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EDX12_15_UnifiedL3CacheAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int unifiedL3CacheAssociativity = ExtractBits(cpuInfo[3], 12, 4);

    return unifiedL3CacheAssociativity;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EDX16_17_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 16, 2);

    return reserved;
}

/* Unified L3 cache size in 512 KB chunks. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EDX18_31_UnifiedL3CacheSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int unifiedL3CacheSize = ExtractBits(cpuInfo[3], 18, 14);

    return unifiedL3CacheSize;
}

// Intel
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EAX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    return cpuInfo[0];
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EBX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    return cpuInfo[1];
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000006ECX0_7_LineSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);
    unsigned int lineSize = cpuInfo[2] & 0xff;

    return lineSize;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006ECX8_11_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 8, 4);

    return reserved;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000006ECX12_15_Associativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);
    unsigned int associativity = (cpuInfo[2] >> 12) & 0x0f;

    return associativity;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX80000006ECX16_31_CacheSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);
    unsigned int cacheSize = (cpuInfo[2] >> 16) & 0xffff;

    return cacheSize;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    return cpuInfo[3];
}

//AMD
/* L2 TLB parameters, 2M/4M pages - Instruction table entries. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EAX0_11_L2TableParameters2M4MPagesInstructionTableEntries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int instructionTableEntries = ExtractBits(cpuInfo[0], 0, 12);

    return instructionTableEntries;
}

/* L2 TLB parameters, 2M/4M pages - Instruction table associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EAX12_15_L2TableParameters2M4MPagesInstructionTableAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int instructionTableAssociativity = ExtractBits(cpuInfo[0], 12, 4);

    return instructionTableAssociativity;
}

/* L2 TLB parameters, 2M/4M pages - Data table entries. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EAX16_27_L2TableParameters2M4MPagesDataTableEntries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int dataTableEntries = ExtractBits(cpuInfo[0], 16, 12);

    return dataTableEntries;
}

/* L2 TLB parameters, 2M/4M pages - Data table associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EAX28_31_L2TableParameters2M4MPagesDataTableAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int dataTableAssociativity = ExtractBits(cpuInfo[0], 28, 4);

    return dataTableAssociativity;
}

/* L2 TLB parameters, 4K pages - Instruction table entries. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EBX0_11_L2TableParameters4KPagesInstructionTableEntries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int instructionTableEntries = ExtractBits(cpuInfo[1], 0, 12);

    return instructionTableEntries;
}

/* L2 TLB parameters, 4K pages - Instruction table associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EBX12_15_L2TableParameters4KPagesInstructionTableAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int instructionTableAssociativity = ExtractBits(cpuInfo[1], 12, 4);

    return instructionTableAssociativity;
}

/* L2 TLB parameters, 4K pages - Data table entries. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EBX16_27_L2TableParameters4KPagesDataTableEntries()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int dataTableEntries = ExtractBits(cpuInfo[1], 16, 12);

    return dataTableEntries;
}

/* L2 TLB parameters, 4K pages - Data table associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EBX28_31_L2TableParameters4KPagesDataTableAssociativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int dataTableAssociativity = ExtractBits(cpuInfo[1], 28, 4);

    return dataTableAssociativity;
}

/* Cache Line Size. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006ECX0_7_CacheLineSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int instructionTableEntries = ExtractBits(cpuInfo[2], 0, 8);

    return instructionTableEntries;
}

/* LPT. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006ECX8_11_LPT()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int instructionTableEntries = ExtractBits(cpuInfo[2], 8, 4);

    return instructionTableEntries;
}

/* L2 Associativity. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006ECX12_15_L2Associativity()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int l2Associativity = ExtractBits(cpuInfo[2], 12, 4);

    return l2Associativity;
}

/* Cache size in 1K units. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000006ECX16_31_CacheSizeIn1kUnits()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000006, 0);

    unsigned int cacheSizeIn1kUnits = ExtractBits(cpuInfo[2], 16, 16);

    return cacheSizeIn1kUnits;
}

/* Reserved. (same as Intel)*/
//extern "C" __declspec(dllexport) int __cdecl GetEAX80000006EDX0_31_Reserved()
//{
//    int cpuInfo[4];
//    __cpuidex(cpuInfo, 0x80000006, 0);

//    return cpuInfo[3];
//}

#pragma endregion

#pragma region EAX=0x80000007: Processor Power Management Information and RAS Capabilities

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000007EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000007EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000007ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000007EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

//EAX
/* Number of Monitors (MSR C001_008[01]h etc.). */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000007EAX0_7_NumberOfMonitors()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int numberOfMonitors = ExtractBits(cpuInfo[0], 0, 8);

    return numberOfMonitors;
}

/* Version (01h). */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000007EAX8_15_Version()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int version = ExtractBits(cpuInfo[0], 8, 8);

    return version;
}

/* Maximum wrap time in ms. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000007EAX16_31_MaximumWrapTimeInMs()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int maximumWrapTime = ExtractBits(cpuInfo[0], 16, 16);

    return maximumWrapTime;
}

//EBX
/* MCA overflow recovery - (MCAOVR). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EBX0_MCAOVR_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int mcaovrSupported = ExtractBits(cpuInfo[1], 0, 1);

    return (bool)mcaovrSupported;
}

/* Software uncorrectable error containment and recovery - (SUCCOR). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EBX1_SUCCOR_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int succorSupported = ExtractBits(cpuInfo[1], 1, 1);

    return (bool)succorSupported;
}

/* Hardware assert (MSR C001_10[DF...C0]h) - (HWA). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EB2_HWA_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int hwaSupported = ExtractBits(cpuInfo[1], 2, 1);

    return (bool)hwaSupported;
}

/* Scalable MCA (more banks, MCA ext regs, DOER/SEER roles) - (SCMCA). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EBX3_SCMCA_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int scmcaSupported = ExtractBits(cpuInfo[1], 3, 1);

    return (bool)scmcaSupported;
}

/* Platform first error handling (MSR C001_012[0-2]h) - (PFEH). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EBX4_PFEH_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int pfehSupported = ExtractBits(cpuInfo[1], 4, 1);

    return (bool)pfehSupported;
}

/* Lightweight SMI (MSR C001_012[3-4]h) - (LWSMI). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EBX5_LWSMI_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int lwsmiSupported = ExtractBits(cpuInfo[1], 5, 1);

    return (bool)lwsmiSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000007EBX6_14_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 6, 9);

    return reserved;
}

/* MCA query (MSR C000_042[0-3]h) - (MCA_Q). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EBX15_MCA_Q_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int mca_qSupported = ExtractBits(cpuInfo[1], 15, 1);

    return (bool)mca_qSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000007EBX16_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 16, 16);

    return reserved;
}

//ECX
/* Ratio of power accumulator sample period to GTSC counter period. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000007ECX0_31_RatioOfPowerAccumulatorSamplePeriodToGTSCCounterPeriod()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    return cpuInfo[2];
}

//EDX
/* Temperature sensor - (TS). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX0_TS_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int tsSupported = ExtractBits(cpuInfo[3], 0, 1);

    return (bool)tsSupported;
}

/* Frequency ID control - (FID). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX1_FID_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int fidSupported = ExtractBits(cpuInfo[3], 1, 1);

    return (bool)fidSupported;
}

/* Voltage ID control - (VID). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX2_VID_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int vidSupported = ExtractBits(cpuInfo[3], 2, 1);

    return (bool)vidSupported;
}

/* Thermal trip - (TTP). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX3_TTP_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int ttpSupported = ExtractBits(cpuInfo[3], 3, 1);

    return (bool)ttpSupported;
}

/* Thermal monitoring - (TM). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX4_TM_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int tmSupported = ExtractBits(cpuInfo[3], 4, 1);

    return (bool)tmSupported;
}

/* Software thermal control - (STC). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX5_STC_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int stcSupported = ExtractBits(cpuInfo[3], 5, 1);

    return (bool)stcSupported;
}

/* 100 MHz multiplier steps - (MUL100). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX6_MUL100_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int mul100Supported = ExtractBits(cpuInfo[3], 6, 1);

    return (bool)mul100Supported;
}

/* Hardware P-state support - (HWPS). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX7_HWPS_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int hwpsSupported = ExtractBits(cpuInfo[3], 7, 1);

    return (bool)hwpsSupported;
}

/* Invariant TSC - (ITSC). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX8_ITSC_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int itscSupported = ExtractBits(cpuInfo[3], 8, 1);

    return (bool)itscSupported;
}

/* Core performance boost - (CPB). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX9_CPB_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int cpbSupported = ExtractBits(cpuInfo[3], 9, 1);

    return (bool)cpbSupported;
}

/* Read-only MPERF/APERF (MSR C000_00E[78]h) - (EFRO). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX10_EFRO_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int efroSupported = ExtractBits(cpuInfo[3], 10, 1);

    return (bool)efroSupported;
}

/* Processor feedback interface (see EAX) - (PFI). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX11_PFI_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int pfiSupported = ExtractBits(cpuInfo[3], 11, 1);

    return (bool)pfiSupported;
}

/* Processor accumulator (MSR C001_007Ah) - (PA). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX12_PA_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int paSupported = ExtractBits(cpuInfo[3], 12, 1);

    return (bool)paSupported;
}

/* Connected standby - (CSB). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX13_CSB_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int csbSupported = ExtractBits(cpuInfo[3], 13, 1);

    return (bool)csbSupported;
}

/* Running average power limit - (RAPL). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX14_RAPL_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int raplSupported = ExtractBits(cpuInfo[3], 14, 1);

    return (bool)raplSupported;
}

/* CPPC fast - (CPPC_FAST). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX15_CPPC_FAST_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int cppcFastSupported = ExtractBits(cpuInfo[3], 15, 1);

    return (bool)cppcFastSupported;
}

/* CPPC performance priority - (CPPC_PRIO). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000007EDX16_CPPC_PRIO_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int cppcPrioSupported = ExtractBits(cpuInfo[3], 16, 1);

    return (bool)cppcPrioSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000007EDX17_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000007, 0);

    unsigned int reserved = ExtractBits(cpuInfo[3], 17, 15);

    return reserved;
}

#pragma endregion

#pragma region EAX=0x80000008: Virtual and Physical Address Sizes

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000008EAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000008EBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000008ECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000008EDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

/* Size and range fields in EAX. */
/* Number of Physical Address Bits. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000008EAX0_7_NumberOfPhysicalAddressBits()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int numberOfPhysicalAddressBits = ExtractBits(cpuInfo[0], 0, 8);

    return numberOfPhysicalAddressBits;
}

/* Number of Linear Address Bits. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000008EAX8_15_NumberOfLinearAddressBits()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int numberOfLinearAddressBits = ExtractBits(cpuInfo[0], 8, 8);

    return numberOfLinearAddressBits;
}

/* Guest Physical Address Size. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000008EAX16_23_GuestPhysicalAddressSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int guestPhysicalAddressSize = ExtractBits(cpuInfo[0], 16, 8);

    return guestPhysicalAddressSize;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000008EAX24_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 24, 8);

    return reserved;
}

/* Feature bits in EBX. */
/* CLZERO instruction - (clzero). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX0_CLZERO_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int clzeroSupported = ExtractBits(cpuInfo[1], 0, 1);

    return (bool)clzeroSupported;
}

/* Retired instruction count MSR (C000_00E9h) supported - (retired_instr). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX1_RetiredInstr_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int retiredInstrSupported = ExtractBits(cpuInfo[1], 1, 1);

    return (bool)retiredInstrSupported;
}

/* XRSTOR restores FP errors - (xrstor_fp_err). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX2_XRSTOR_FP_ERR_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int xrstorFpErrSupported = ExtractBits(cpuInfo[1], 2, 1);

    return (bool)xrstorFpErrSupported;
}

/* INVLPGB and TLBSYNC instructions - (invlpgb). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX3_INVLPGB_TLBSYNC_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int invlpgbTlbsyncSupported = ExtractBits(cpuInfo[1], 3, 1);

    return (bool)invlpgbTlbsyncSupported;
}

/* RDPRU instruction - (rdpru). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX4_RDPRU_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int rdpruSupported = ExtractBits(cpuInfo[1], 4, 1);

    return (bool)rdpruSupported;
}

/* PlayStation 5: Execute-Only Memory - (xotext). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX5_XOTEXT_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int xotextSupported = ExtractBits(cpuInfo[1], 5, 1);

    return (bool)xotextSupported;
}

/* Memory Bandwidth Enforcement - (mbe). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX6_MBE_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int mbeSupported = ExtractBits(cpuInfo[1], 6, 1);

    return (bool)mbeSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX7_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 7, 1);

    return (bool)reservedSupported;
}

/* MCOMMIT instruction - (mcommit). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX8_MCOMMIT_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int mcommitSupported = ExtractBits(cpuInfo[1], 8, 1);

    return (bool)mcommitSupported;
}

/* WBNOINVD instruction - (wbnoinvd). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX9_WBNOINVD_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int wbnoinvdSupported = ExtractBits(cpuInfo[1], 9, 1);

    return (bool)wbnoinvdSupported;
}

/* LBR extensions v1 - (LBR_EXT_V1). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX10_LBR_EXT_V1_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int lbrExtV1Supported = ExtractBits(cpuInfo[1], 10, 1);

    return (bool)lbrExtV1Supported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX11_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int reservedSupported = ExtractBits(cpuInfo[1], 11, 1);

    return (bool)reservedSupported;
}

/* Indirect Branch Prediction Barrier (performed by writing 1 to bit 0 of PRED_CMD (MSR 049h)) - (IBPB). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX12_IBPB_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int ibpbSupported = ExtractBits(cpuInfo[1], 12, 1);

    return (bool)ibpbSupported;
}

/* WBINVD and WBNOINVD are interruptible - (wbinvd_int). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX13_WBINVD_INT_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int wbinvdIntSupported = ExtractBits(cpuInfo[1], 13, 1);

    return (bool)wbinvdIntSupported;
}

/* Indirect Branch Restricted Speculation - (IBRS). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX14_IBRS_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int ibrsSupported = ExtractBits(cpuInfo[1], 14, 1);

    return (bool)ibrsSupported;
}

/* Single Thread Indirect Branch Prediction mode - (STIBP). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX15_STIBP_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int stibpSupported = ExtractBits(cpuInfo[1], 15, 1);

    return (bool)stibpSupported;
}

/* IBRS mode has enhanced performance and should be left always on - (IbrsAlwaysOn). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX16_IBRS_ALWAYS_ON_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int ibrsAlwaysOnSupported = ExtractBits(cpuInfo[1], 16, 1);

    return (bool)ibrsAlwaysOnSupported;
}

/* STIBP mode has enhanced performance and should be left always on - (STIBPAlwaysOn). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX17_STIBP_ALWAYS_ON_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int stibpAlwaysOnSupported = ExtractBits(cpuInfo[1], 17, 1);

    return (bool)stibpAlwaysOnSupported;
}

/* IBRS preferred over software - (ibrs_preferred). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX18_IBRS_PREFERRED_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int ibrsPreferredSupported = ExtractBits(cpuInfo[1], 18, 1);

    return (bool)ibrsPreferredSupported;
}

/* IBRS provides Same Mode Protection - (ibrs_same_mode_protection). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX19_IBRS_SAME_MODE_PROTECTION_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int ibrsSameModeProtectionSupported = ExtractBits(cpuInfo[1], 19, 1);

    return (bool)ibrsSameModeProtectionSupported;
}

/* EFER.LMSLE is unsupported - (no_efer_lmsle). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX20_NO_EFER_LMSLE_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int noEferLmsleSupported = ExtractBits(cpuInfo[1], 20, 1);

    return (bool)noEferLmsleSupported;
}

/* INVLPGB support for nested pages - (invlpgb_nested). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX21_INVLPGB_NESTED_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int invlpgbNestedSupported = ExtractBits(cpuInfo[1], 21, 1);

    return (bool)invlpgbNestedSupported;
}

/* LBR TSX info - (LBR_TSX). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX22_LBR_TSX_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int lbrTsxBits = ExtractBits(cpuInfo[1], 22, 1);

    return (bool)lbrTsxBits;
}

/* Protected Processor Inventory Number - PPIN_CTL(C001_02F0) and PPIN(C001_02F1) MSRs are present - (ppin). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX23_PPIN_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int ppinSupported = ExtractBits(cpuInfo[1], 23, 1);

    return (bool)ppinSupported;
}

/* Speculative Store Bypass Disable - (ssbd). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX24_SSBD_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int ssbdSupported = ExtractBits(cpuInfo[1], 24, 1);

    return (bool)ssbdSupported;
}

/* Speculative Store Bypass Disable Legacy - (ssbd_legacy). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX25_SSBD_LEGACY_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int ssbdLegacySupported = ExtractBits(cpuInfo[1], 25, 1);

    return (bool)ssbdLegacySupported;
}

/* Speculative Store Bypass Disable Not Required - (ssbd_no). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX26_SSBD_NO_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int ssbdNoSupported = ExtractBits(cpuInfo[1], 26, 1);

    return (bool)ssbdNoSupported;
}

/* Collaborative Processor Performance Control - (cppc). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX27_CPPC_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int cppcSupported = ExtractBits(cpuInfo[1], 27, 1);

    return (bool)cppcSupported;
}

/* Predictive Store Forward Disable - (psfd). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX28_PSFD_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int psfdSupported = ExtractBits(cpuInfo[1], 28, 1);

    return (bool)psfdSupported;
}

/* Branch Type Confusion: Processor not affected - (btc_no). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX29_BTC_NO_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int btcNoSupported = ExtractBits(cpuInfo[1], 29, 1);

    return (bool)btcNoSupported;
}

/* IBPB (see bit 12) also clears return address predictor - (IBPB_RET). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX30_IBPB_RET_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int ibpbRetSupported = ExtractBits(cpuInfo[1], 30, 1);

    return (bool)ibpbRetSupported;
}

/* Branch Sampling Support - (branch_sampling). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000008EBX31_BRANCH_SAMPLING_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int branchSamplingSupported = ExtractBits(cpuInfo[1], 31, 1);

    return (bool)branchSamplingSupported;
}

/* Size and range fields in ECX. */
/* Number of Physical Threads in processor (minus 1). */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000008ECX0_7_NumberOfPhysicalThreadsInProcessorMinus1()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int numberOfPhysicalThreads = ExtractBits(cpuInfo[2], 0, 8);

    return numberOfPhysicalThreads;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000008ECX8_11_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 8, 4);

    return reserved;
}

/* APIC ID Size. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000008ECX12_15_APIC_IDSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int apicIdSize = ExtractBits(cpuInfo[2], 12, 4);

    return apicIdSize;
}

/* Performance Timestamp Counter size. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000008ECX16_17_PerformanceTimestampCounterSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int performanceTimestampCounterSize = ExtractBits(cpuInfo[2], 16, 2);

    return performanceTimestampCounterSize;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000008ECX18_31_Reserverd()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 18, 14);

    return reserved;
}

/* Size and range fields in EDX. */
/* Maximum page count for INVLPGB instruction. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000008EDX0_15_MaximumPageCountForINVLPGBInstruction()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int maximumPageCount = ExtractBits(cpuInfo[3], 0, 16);

    return maximumPageCount;
}

/* Maximum ECX value recognized by RDPRU instruction. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000008EDX16_31_MaximumECXValueForRDPRUInstruction()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000008, 0);

    unsigned int maximumECXValue = ExtractBits(cpuInfo[3], 16, 16);

    return maximumECXValue;
}

#pragma endregion

#pragma region EAX=0x80000009: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x8000000A: SVM features

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000000AEAX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000000A, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[0], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000000AEBX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000000A, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[1], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000000AECX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000000A, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[2], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000000AEDX()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000000A, 0);
    char binaryStr[33];
    IntToBinary32(cpuInfo[3], binaryStr);

    char* result = (char*)malloc(33);
    if (result) {
        strcpy_s(result, 33, binaryStr);
    }
    return result;
}

#pragma endregion

#pragma region EAX=0x8000000B-EAX=0x80000018: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x80000019: TLB configuration descriptors

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000019EAX()
{
    return GetCustom(0x80000019, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000019EBX()
{
    return GetCustom(0x80000019, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000019ECX()
{
    return GetCustom(0x80000019, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000019EDX()
{
    return GetCustom(0x80000019, 0, 3);
}

#pragma endregion

#pragma region EAX=0x8000001A: Performance optimization identifiers

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001AEAX()
{
    return GetCustom(0x8000001A, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001AEBX()
{
    return GetCustom(0x8000001A, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001AECX()
{
    return GetCustom(0x8000001A, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001AEDX()
{
    return GetCustom(0x8000001A, 0, 3);
}

#pragma endregion

#pragma region EAX=0x8000001B: IBS Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001BEAX()
{
    return GetCustom(0x8000001B, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001BEBX()
{
    return GetCustom(0x8000001B, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001BECX()
{
    return GetCustom(0x8000001B, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001BEDX()
{
    return GetCustom(0x8000001B, 0, 3);
}

#pragma endregion

#pragma region EAX=0x8000001C: LWP Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001CEAX()
{
    return GetCustom(0x8000001C, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001CEBX()
{
    return GetCustom(0x8000001C, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001CECX()
{
    return GetCustom(0x8000001C, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001CEDX()
{
    return GetCustom(0x8000001C, 0, 3);
}

#pragma endregion

#pragma region EAX=0x8000001D: Cache configuration descriptors

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001DEAX(int ecxSubLeaf)
{
    return GetCustom(0x0000001D, ecxSubLeaf, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001DEBX(int ecxSubLeaf)
{
    return GetCustom(0x0000001D, ecxSubLeaf, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001DECX(int ecxSubLeaf)
{
    return GetCustom(0x0000001D, ecxSubLeaf, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001DEDX(int ecxSubLeaf)
{
    return GetCustom(0x0000001D, ecxSubLeaf, 3);
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001DEAX0_4_CacheType(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int cacheType = ExtractBits(cpuInfo[0], 0, 5);

    return cacheType;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001DEAX5_7_CacheLevel(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int cacheLevel = ExtractBits(cpuInfo[0], 5, 3);

    return cacheLevel;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001DEAX8_SelfInitCacheLevel(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int selfInitCacheLevel = ExtractBits(cpuInfo[0], 8, 1);

    return selfInitCacheLevel;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001DEAX9_FullyAssociativeCache(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int fullyAssociativeCache = ExtractBits(cpuInfo[0], 9, 1);

    return fullyAssociativeCache;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001DEAX10_13_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[0], 10, 4);

    return reservedBits;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001DEAX14_25_MaxNumAddrIDsForLogicalProcsSharingThisCacheMinusOne(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int max = ExtractBits(cpuInfo[0], 14, 12);

    return max;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001DEAX26_31_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int max = ExtractBits(cpuInfo[0], 26, 6);

    return max;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001DEBX0_11_SystemCoherencyLineSizeInBytesMinusOne(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int lineSize = ExtractBits(cpuInfo[1], 0, 12);

    return lineSize;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001DEBX12_21_PhysicalLinePartitionsMinusOne(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int physicalLinePartitions = ExtractBits(cpuInfo[1], 12, 10);

    return physicalLinePartitions;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001DEBX22_31_WaysOfCacheAssociativityMinusOne(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int waysOfCacheAssociativity = ExtractBits(cpuInfo[1], 22, 10);

    return waysOfCacheAssociativity;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001DECX0_31_NumberOfSetsInCacheMinusOne(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    return cpuInfo[2];
}

// For any caches that are valid and not fully-associative, the value returned in ECX 
// is the number of sets in the cache minus 1. (For fully-associative caches, ECX 
// should be treated as if it return the value 0.) For any given cache described by a 
// sub-leaf of CPUID leaf 4 or 8000'001Dh, the total cache size in bytes can be 
// computed as:
// CacheSize = (EBX[11:0] + 1) * (EBX[21:12] + 1) * (EBX[31:22] + 1) * (ECX + 1)
extern "C" __declspec(dllexport) int __cdecl GetEAX8000001DTotalCacheSizeInBytes(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int ebx11_0 = ExtractBits(cpuInfo[1], 0, 12);
    unsigned int ebx21_12 = ExtractBits(cpuInfo[1], 12, 10);
    unsigned int ebx31_22 = ExtractBits(cpuInfo[1], 22, 10);
    unsigned int ecx = cpuInfo[2];

    unsigned int cacheSize = (ebx11_0 + 1) * (ebx21_12 + 1) * (ebx31_22 + 1) * (ecx + 1);

    return cacheSize;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001D_EDX0_WBINVDCacheInvalidationExecutionScope(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int wbinvdCacheInvalidationExecutionScope = ExtractBits(cpuInfo[3], 0, 1);

    return wbinvdCacheInvalidationExecutionScope;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001D_EDX1_CacheInclusiveness(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int cacheInclusiveness = ExtractBits(cpuInfo[3], 1, 1);

    return cacheInclusiveness;
}

extern "C" __declspec(dllexport) int __cdecl GetEAX8000001D_EDX2_31_Reserved(int ecxSubLeaf)
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x8000001D, ecxSubLeaf);

    unsigned int reservedBits = ExtractBits(cpuInfo[3], 2, 29);

    return reservedBits;
}

#pragma endregion

#pragma region EAX=0x8000001E: APIC/unit/node information

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001EEAX()
{
    return GetCustom(0x8000001E, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001EEBX()
{
    return GetCustom(0x8000001E, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001EECX()
{
    return GetCustom(0x8000001E, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001EEDX()
{
    return GetCustom(0x8000001E, 0, 3);
}

#pragma endregion

#pragma region EAX=0x8000001F: Encrypted Memory Capabilities / SME/SEV information

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001FEAX()
{
    return GetCustom(0x8000001F, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001FEBX()
{
    return GetCustom(0x8000001F, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001FECX()
{
    return GetCustom(0x8000001F, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8000001FEDX()
{
    return GetCustom(0x8000001F, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80000020: Platform QoS enumeration

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000020EAX()
{
    return GetCustom(0x80000020, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000020EBX()
{
    return GetCustom(0x80000020, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000020ECX()
{
    return GetCustom(0x80000020, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000020EDX()
{
    return GetCustom(0x80000020, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80000021: Extended Feature Identification / Feature Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000021EAX()
{
    return GetCustom(0x80000021, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000021EBX()
{
    return GetCustom(0x80000021, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000021ECX()
{
    return GetCustom(0x80000021, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000021EDX()
{
    return GetCustom(0x80000021, 0, 3);
}

// EAX
/* Processor ignores nested data breakpoints. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX0_ProcessorIgnoresNestedDataBreakpointsIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int processorIgnoresNestedDataBreakpoints = ExtractBits(cpuInfo[0], 0, 1);

    return (bool)processorIgnoresNestedDataBreakpoints;
}

/* FS_BAS, GS_BAS, and KERNEL_GS_BAS writes are non-serializing. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX1_FS_BAS_GS_BAS_And_KERNEL_GS_BAS_WritesAreNonserializingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int fsBasGsBasAndKernelGsBasWritesAreNonserializing = ExtractBits(cpuInfo[0], 1, 1);

    return (bool)fsBasGsBasAndKernelGsBasWritesAreNonserializing;
}

/* LFENCE always dispatch serializing. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX2_LFENCE_AlwaysDispatchSerializingIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int lfenceAlwaysDispatchSerializing = ExtractBits(cpuInfo[0], 2, 1);

    return (bool)lfenceAlwaysDispatchSerializing;
}

/* SMM paging configuration lock. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX3_SMM_Paging_Configuration_LockIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int smmPagingConfigurationLock = ExtractBits(cpuInfo[0], 3, 1);

    return (bool)smmPagingConfigurationLock;
}

/* Was: TSX_CTL MSR (C000_0107h) not supported (Zen4) Now: TLBSYNC_SFW_NO. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX4_TLBSYNC_SFW_NOIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int tlbsyncSfwNo = ExtractBits(cpuInfo[0], 4, 1);

    return (bool)tlbsyncSfwNo;
}

/* VERW for TSA mitigation. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX5_VERW_ForTSA_MitigationIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int verwForTSA_Mitigation = ExtractBits(cpuInfo[0], 5, 1);

    return (bool)verwForTSA_Mitigation;
}

/* Null sreg.sel load also clears sreg.bas and sreg.lim. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX6_NullSregSelLoadAlsoClearsSregBasAndSregLimIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int nullSregSelLoadAlsoClearsSregBasAndSregLim = ExtractBits(cpuInfo[0], 6, 1);

    return (bool)nullSregSelLoadAlsoClearsSregBasAndSregLim;
}

/* UAIv1, EFER.UAI_V1_E. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX7_UAIv1_EFER_UAI_V1_EIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int uaiv1EferUaiV1E = ExtractBits(cpuInfo[0], 7, 1);

    return (bool)uaiv1EferUaiV1E;
}

/* Automatic IBRS. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX8_AutomaticIBRSIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int automaticIBRS = ExtractBits(cpuInfo[0], 8, 1);

    return (bool)automaticIBRS;
}

/* SMM_CTL MSR (C001_0116h) not supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX9_SMM_CTL_MSR_NotSupportedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int smmCtlMsrNotSupported = ExtractBits(cpuInfo[0], 9, 1);

    return (bool)smmCtlMsrNotSupported;
}

/* Fast short REP STOSB. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX10_FastShortREPSTOSBIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int fastShortREPSTOSB = ExtractBits(cpuInfo[0], 10, 1);

    return (bool)fastShortREPSTOSB;
}

/* Fast short REPE CMPSB. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX11_FastShortREPE_CMPSBIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int fastShortREPE_CMPSB = ExtractBits(cpuInfo[0], 11, 1);

    return (bool)fastShortREPE_CMPSB;
}

/* PerfEvtSel2[PreciseRetire]. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX12_PerfEvtSel2_PreciseRetireIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int perfEvtSel2PreciseRetire = ExtractBits(cpuInfo[0], 12, 1);

    return (bool)perfEvtSel2PreciseRetire;
}

/* PREFETCH_CTRL MSR. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX13_PREFETCH_CTRL_MSRIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int prefetchedCtrlMsr = ExtractBits(cpuInfo[0], 13, 1);

    return (bool)prefetchedCtrlMsr;
}

/* L2 TLB sizes are encoded as multiples of 32. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX14_L2_TLB_Sizes_Are_Encoded_As_Multiples_Of_32IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int l2TlbSizesAreEncodedAsMultiplesOf32 = ExtractBits(cpuInfo[0], 14, 1);

    return (bool)l2TlbSizesAreEncodedAsMultiplesOf32;
}

/* Enhanced REP MOVSB/STOSB. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX15_Enhanced_REP_MOVSB_STOSBIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int enhancedRepMovsbStosb = ExtractBits(cpuInfo[0], 15, 1);

    return (bool)enhancedRepMovsbStosb;
}

/* 0Fh,01h,/7 opcode space is reserved for AMD use. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX16_0Fh_01h_7_Opcode_Space_Is_Reserved_For_AMD_UseIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int _0Fh_01h_7_Opcode_Space_Is_Reserved_For_AMD_Use = ExtractBits(cpuInfo[0], 16, 1);

    return (bool)_0Fh_01h_7_Opcode_Space_Is_Reserved_For_AMD_Use;
}

/* CPUID at CPL>0 outside SMM may #GP – HWCR[35] = enable bit. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX17_CPUID_At_CPL0_Outside_SMM_May_GPIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int cpuidAtCpl0OutsideSmmMayGp = ExtractBits(cpuInfo[0], 17, 1);

    return (bool)cpuidAtCpl0OutsideSmmMayGp;
}

/* EPSF – enhanced PSF. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX18_EPSF_Enhanced_PSFIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int epsfEnhancedPsf = ExtractBits(cpuInfo[0], 18, 1);

    return (bool)epsfEnhancedPsf;
}

/* Fast short REP SCASB. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX19_Fast_Short_REP_SCASBIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int fastShortRepScasb = ExtractBits(cpuInfo[0], 19, 1);

    return (bool)fastShortRepScasb;
}

/* PREFETCHIT0/PREFETCHIT1. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX20_PREFETCHIT0_PREFETCHIT1IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int prefetchedCtrlMsr = ExtractBits(cpuInfo[0], 20, 1);

    return (bool)prefetchedCtrlMsr;
}

/* FP512 downgraded to FP256, via HWCR[34]=1. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX21_FP512_Downgraded_To_FP256_Via_HWCR34IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int fp512DowngradedToFP256 = ExtractBits(cpuInfo[0], 21, 1);

    return (bool)fp512DowngradedToFP256;
}

/* Workload class, extended leaf 8000_0027h. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX22_Workload_Class_Extended_Leaf_8000_0027hIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int workloadClass = ExtractBits(cpuInfo[0], 22, 1);

    return (bool)workloadClass;
}

/* AVX512BMM – VBMAC[OR,XOR]16X16X16, VBITREVB. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX23_AVX512BMM_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int avx512bmmSupported = ExtractBits(cpuInfo[0], 23, 1);

    return (bool)avx512bmmSupported;
}

/* ERAPS. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX24_ERAPS_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int erapsSupported = ExtractBits(cpuInfo[0], 24, 1);

    return (bool)erapsSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX25_Reserved_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int reserved = ExtractBits(cpuInfo[0], 25, 1);

    return (bool)reserved;
}

/* UAIv2, EFER.UAI_[S,U]_E, CR3.LAM_U_57. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX26_UAIv2_EFER_UAI_S_U_E_CR3_LAM_U_57_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int uaiv2Supported = ExtractBits(cpuInfo[0], 26, 1);

    return (bool)uaiv2Supported;
}

/* PRED_CMD.SBPB. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX27_PRED_CMD_SBPB_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int predCmdSbpbSupported = ExtractBits(cpuInfo[0], 27, 1);

    return (bool)predCmdSbpbSupported;
}

/* PRED_CMD.IBPB clears all branch type predictions. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX28_PRED_CMD_Ibpb_Clears_All_Branch_Type_Predictions_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int predCmdIbpbSupported = ExtractBits(cpuInfo[0], 28, 1);

    return (bool)predCmdIbpbSupported;
}

/* SRSO_NO. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX29_SRSO_NO_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int srsoNoSupported = ExtractBits(cpuInfo[0], 29, 1);

    return (bool)srsoNoSupported;
}

/* SRSO_USER_KERNEL_NO. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX30_SRSO_USER_KERNEL_NO_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int srsoUserKernelNoSupported = ExtractBits(cpuInfo[0], 30, 1);

    return (bool)srsoUserKernelNoSupported;
}

/* SRSO_MSR_FIX – MSR_BP_CFG[BpSpecReduce] = SRSO mitigation. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021EAX31_SRSO_MSR_FIX_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int srsoMsrFixSupported = ExtractBits(cpuInfo[0], 31, 1);

    return (bool)srsoMsrFixSupported;
}

// EBX
/* Microcode patch block (MPB) size in 16-byte multiples. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000021EBX0_15_MPBSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int mpbSize = ExtractBits(cpuInfo[1], 0, 16);

    return mpbSize;
}

/* RAP size (Zen5: 64, if 0: assume 32). */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000021EBX16_23_RAPSize()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int rapSize = ExtractBits(cpuInfo[1], 16, 8);

    return rapSize;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000021EBX24_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int reserved = ExtractBits(cpuInfo[1], 24, 8);

    return reserved;
}

// ECX
/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021ECX0_ReservedIsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 0, 1);

    return (bool)reserved;
}

/* TSA_SQ_NO (TSA affects Zen3/Zen4, but not pre-Zen3 or Zen5 – if unaffected, HV could synthesize it). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021ECX1_TSA_SQ_NO_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int tsaSqNoSupported = ExtractBits(cpuInfo[2], 1, 1);

    return (bool)tsaSqNoSupported;
}

/* TSA_L1_NO (TSA affects Zen3/Zen4, but not pre-Zen3 or Zen5 – if unaffected, HV could synthesize it). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021ECX2_TSA_L1_NO_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int tsaL1NoSupported = ExtractBits(cpuInfo[2], 2, 1);

    return (bool)tsaL1NoSupported;
}

/* ThreadPatchLevel – MSR C001_0023h for last patch loaded by thread. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021ECX3_ThreadPatchLevel_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int threadPatchLevelSupported = ExtractBits(cpuInfo[2], 3, 1);

    return (bool)threadPatchLevelSupported;
}

/* AspPatchAuth – ASP authenticaed microcode patch load. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021ECX4_AspPatchAuth_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int aspPatchAuthSupported = ExtractBits(cpuInfo[2], 4, 1);

    return (bool)aspPatchAuthSupported;
}

/* OobPatchLoad – out-of-band microcode patch load. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021ECX5_OobPatchLoad_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int oobPatchLoadSupported = ExtractBits(cpuInfo[2], 5, 1);

    return (bool)oobPatchLoadSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021ECX6_Reserved_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 6, 1);

    return (bool)reserved;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021ECX7_Reserved_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 7, 1);

    return (bool)reserved;
}

/* BTB_CTX_ISOLATION (BP in one context [US/SV and guest/host] only influenced by same context). */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021ECX8_BTB_CTX_ISOLATION_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int btbCtxIsolationSupported = ExtractBits(cpuInfo[2], 8, 1);

    return (bool)btbCtxIsolationSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021ECX9_Reserved_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 9, 1);

    return (bool)reserved;
}

/* SameFpWidthReporting – HWCR.ReportSameFpWidth supported. */
extern "C" __declspec(dllexport) bool __cdecl GetEAX80000021ECX10_SameFpWidthReporting_IsSupported()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int sameFpWidthReportingSupported = ExtractBits(cpuInfo[2], 10, 1);

    return (bool)sameFpWidthReportingSupported;
}

/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000021ECX11_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    unsigned int reserved = ExtractBits(cpuInfo[2], 11, 21);

    return reserved;
}

// EDX
/* Reserved. */
extern "C" __declspec(dllexport) int __cdecl GetEAX80000021EDX0_31_Reserved()
{
    int cpuInfo[4];
    __cpuidex(cpuInfo, 0x80000021, 0);

    return cpuInfo[3];
}

#pragma endregion

#pragma region EAX=0x80000022: Extended performance monitoring and debug information

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000022EAX()
{
    return GetCustom(0x80000022, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000022EBX()
{
    return GetCustom(0x80000022, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000022ECX()
{
    return GetCustom(0x80000022, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000022EDX()
{
    return GetCustom(0x80000022, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80000023: Secure host multi-key memory encryption information

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000023EAX()
{
    return GetCustom(0x80000023, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000023EBX()
{
    return GetCustom(0x80000023, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000023ECX()
{
    return GetCustom(0x80000023, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000023EDX()
{
    return GetCustom(0x80000023, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80000024: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x80000025: Encrypted Memory Capabilities 2 / RMP information

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000025EAX()
{
    return GetCustom(0x80000025, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000025EBX()
{
    return GetCustom(0x80000025, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000025ECX()
{
    return GetCustom(0x80000025, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000025EDX()
{
    return GetCustom(0x80000025, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80000026: Topology enumeration information

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000026EAX()
{
    return GetCustom(0x80000026, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000026EBX()
{
    return GetCustom(0x80000026, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000026ECX()
{
    return GetCustom(0x80000026, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000026EDX()
{
    return GetCustom(0x80000026, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80000027: Workload class information

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000027EAX()
{
    return GetCustom(0x80000027, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000027EBX()
{
    return GetCustom(0x80000027, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000027ECX()
{
    return GetCustom(0x80000027, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80000027EDX()
{
    return GetCustom(0x80000027, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80000028-EAX=0x8000002F: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x80860000: Vendor leaves - Transmeta - Maximum supported leaf and vendor ID string

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860000EAX()
{
    return GetCustom(0x80860000, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860000EBX()
{
    return GetCustom(0x80860000, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860000ECX()
{
    return GetCustom(0x80860000, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860000EDX()
{
    return GetCustom(0x80860000, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80860001: Vendor leaves - Transmeta - Processor information - FMS + Flags

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860001EAX()
{
    return GetCustom(0x80860001, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860001EBX()
{
    return GetCustom(0x80860001, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860001ECX()
{
    return GetCustom(0x80860001, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860001EDX()
{
    return GetCustom(0x80860001, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80860002: Vendor leaves - Transmeta - Processor information - HW/SW Revision

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860002EAX()
{
    return GetCustom(0x80860002, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860002EBX()
{
    return GetCustom(0x80860002, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860002ECX()
{
    return GetCustom(0x80860002, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860002EDX()
{
    return GetCustom(0x80860002, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80860003-EAX=0x80860006: Vendor leaves - Transmeta - CMS Info String

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860003EAX()
{
    return GetCustom(0x80860003, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860003EBX()
{
    return GetCustom(0x80860003, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860003ECX()
{
    return GetCustom(0x80860003, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860003EDX()
{
    return GetCustom(0x80860003, 0, 3);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860004EAX()
{
    return GetCustom(0x80860004, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860004EBX()
{
    return GetCustom(0x80860004, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860004ECX()
{
    return GetCustom(0x80860004, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860004EDX()
{
    return GetCustom(0x80860004, 0, 3);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860005EAX()
{
    return GetCustom(0x80860005, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860005EBX()
{
    return GetCustom(0x80860005, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860005ECX()
{
    return GetCustom(0x80860005, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860005EDX()
{
    return GetCustom(0x80860005, 0, 3);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860006EAX()
{
    return GetCustom(0x80860006, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860006EBX()
{
    return GetCustom(0x80860006, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860006ECX()
{
    return GetCustom(0x80860006, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860006EDX()
{
    return GetCustom(0x80860006, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80860007: Vendor leaves - Transmeta - Processor information - MHz + mV

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860007EAX()
{
    return GetCustom(0x80860007, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860007EBX()
{
    return GetCustom(0x80860007, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860007ECX()
{
    return GetCustom(0x80860007, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860007EDX()
{
    return GetCustom(0x80860007, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80860008: Vendor leaves - Transmeta - Hypervisor Information

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860008EAX()
{
    return GetCustom(0x80860008, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860008EBX()
{
    return GetCustom(0x80860008, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860008ECX()
{
    return GetCustom(0x80860008, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX80860008EDX()
{
    return GetCustom(0x80860008, 0, 3);
}

#pragma endregion

#pragma region EAX=0x80860009-EAX=0x8086000F: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x8C860000: Vendor leaves - Hygon - Extended Feature Flags - Maximum supported leaf and feature flags

extern "C" __declspec(dllexport) char* __cdecl GetEAX8C860000EAX()
{
    return GetCustom(0x8C860000, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8C860000EBX()
{
    return GetCustom(0x8C860000, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8C860000ECX()
{
    return GetCustom(0x8C860000, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8C860000EDX()
{
    return GetCustom(0x8C860000, 0, 3);
}

#pragma endregion

#pragma region EAX=0x8C860001-EAX=0x8C860007: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x8FFFFFF8-EAX=0x8FFFFFFD: Reserved

// TODO:

#pragma endregion

#pragma region EAX=0x8FFFFFFE: AMD Easter Eggs / DEI

extern "C" __declspec(dllexport) char* __cdecl GetEAX8FFFFFFEEAX()
{
    return GetCustom(0x8FFFFFFE, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8FFFFFFEEBX()
{
    return GetCustom(0x8FFFFFFE, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8FFFFFFEECX()
{
    return GetCustom(0x8FFFFFFE, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8FFFFFFEEDX()
{
    return GetCustom(0x8FFFFFFE, 0, 3);
}

#pragma endregion

#pragma region EAX=0x8FFFFFFF: AMD Easter Eggs / AMD Prank Leaf

extern "C" __declspec(dllexport) char* __cdecl GetEAX8FFFFFFFEAX()
{
    return GetCustom(0x8FFFFFFF, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8FFFFFFFEBX()
{
    return GetCustom(0x8FFFFFFF, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8FFFFFFFECX()
{
    return GetCustom(0x8FFFFFFF, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAX8FFFFFFFEDX()
{
    return GetCustom(0x8FFFFFFF, 0, 3);
}

#pragma endregion

#pragma region EAX=0xC0000000: Centaur and Zhaoxin - Highest Extended Function / Maximum Supported Leaf

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000000EAX()
{
    return GetCustom(0xC0000000, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000000EBX()
{
    return GetCustom(0xC0000000, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000000ECX()
{
    return GetCustom(0xC0000000, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000000EDX()
{
    return GetCustom(0xC0000000, 0, 3);
}

#pragma endregion

#pragma region EAX=0xC0000001: Centaur and Zhaoxin - Processor Information

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000001EAX()
{
    return GetCustom(0xC0000001, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000001EBX()
{
    return GetCustom(0xC0000001, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000001ECX()
{
    return GetCustom(0xC0000001, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000001EDX()
{
    return GetCustom(0xC0000001, 0, 3);
}

#pragma endregion

#pragma region EAX=0xC0000002: Centaur - Performance Information - Centaur C5J (Esther)

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000002EAX()
{
    return GetCustom(0xC0000002, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000002EBX()
{
    return GetCustom(0xC0000002, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000002ECX()
{
    return GetCustom(0xC0000002, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000002EDX()
{
    return GetCustom(0xC0000002, 0, 3);
}

#pragma endregion

#pragma region EAX=0xC0000003: Centaur - [speculative interpretation] Processor Serial Number

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000003EAX()
{
    return GetCustom(0xC0000003, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000003EBX()
{
    return GetCustom(0xC0000003, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000003ECX()
{
    return GetCustom(0xC0000003, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000003EDX()
{
    return GetCustom(0xC0000003, 0, 3);
}

#pragma endregion

#pragma region EAX=0xC0000004: Centaur and Zhaoxin - Performance Information - Centaur CN (Isaiah) and Zhaoxin ZX

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000004EAX()
{
    return GetCustom(0xC0000004, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000004EBX()
{
    return GetCustom(0xC0000004, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000004ECX()
{
    return GetCustom(0xC0000004, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000004EDX()
{
    return GetCustom(0xC0000004, 0, 3);
}

#pragma endregion

#pragma region EAX=0xC0000005: Zhaoxin - Isolation Information

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000005EAX()
{
    return GetCustom(0xC0000005, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000005EBX()
{
    return GetCustom(0xC0000005, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000005ECX()
{
    return GetCustom(0xC0000005, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000005EDX()
{
    return GetCustom(0xC0000005, 0, 3);
}

#pragma endregion

#pragma region EAX=0xC0000006: Zhaoxin - Processor Information

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000006EAX()
{
    return GetCustom(0xC0000006, 0, 0);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000006EBX()
{
    return GetCustom(0xC0000006, 0, 1);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000006ECX()
{
    return GetCustom(0xC0000006, 0, 2);
}

extern "C" __declspec(dllexport) char* __cdecl GetEAXC0000006EDX()
{
    return GetCustom(0xC0000006, 0, 3);
}

#pragma endregion

