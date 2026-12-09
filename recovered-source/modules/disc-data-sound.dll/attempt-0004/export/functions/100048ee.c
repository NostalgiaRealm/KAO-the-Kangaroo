/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100048ee FUN_100048ee
 * Signature and identifiers may be inferred. Body: 100048ee-10004960
 * Decompiler message: 
 */

void __cdecl FUN_100048ee(uint param_1)

{
  DWORD *pDVar1;
  uint *puVar2;
  int iVar3;
  
  pDVar1 = FUN_1000496a();
  iVar3 = 0;
  *pDVar1 = param_1;
  puVar2 = &DAT_10007860;
  do {
    if (param_1 == *puVar2) {
      pDVar1 = FUN_10004961();
      *pDVar1 = *(DWORD *)(iVar3 * 8 + 0x10007864);
      return;
    }
    puVar2 = puVar2 + 2;
    iVar3 = iVar3 + 1;
  } while ((int)puVar2 < 0x100079c8);
  if ((0x12 < param_1) && (param_1 < 0x25)) {
    pDVar1 = FUN_10004961();
    *pDVar1 = 0xd;
    return;
  }
  if ((0xbb < param_1) && (param_1 < 0xcb)) {
    pDVar1 = FUN_10004961();
    *pDVar1 = 8;
    return;
  }
  pDVar1 = FUN_10004961();
  *pDVar1 = 0x16;
  return;
}

