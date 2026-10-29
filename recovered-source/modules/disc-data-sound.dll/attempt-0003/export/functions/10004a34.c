/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10004a34 FUN_10004a34
 * Signature and identifiers may be inferred. Body: 10004a34-10004a92
 * Decompiler message: 
 */

void __cdecl FUN_10004a34(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = (param_1 & 0x1f) * 0x24;
  iVar1 = (&DAT_10009440)[(int)param_1 >> 5] + iVar2;
  if (*(int *)(iVar1 + 8) == 0) {
    FUN_10002126(0x11);
    if (*(int *)(iVar1 + 8) == 0) {
      InitializeCriticalSection((LPCRITICAL_SECTION)(iVar1 + 0xc));
      *(int *)(iVar1 + 8) = *(int *)(iVar1 + 8) + 1;
    }
    FUN_10002187(0x11);
  }
  EnterCriticalSection((LPCRITICAL_SECTION)((&DAT_10009440)[(int)param_1 >> 5] + 0xc + iVar2));
  return;
}

