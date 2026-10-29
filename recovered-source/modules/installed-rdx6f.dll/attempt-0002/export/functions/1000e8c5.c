/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000e8c5 FUN_1000e8c5
 * Signature and identifiers may be inferred. Body: 1000e8c5-1000e937
 * Decompiler message: 
 */

void __cdecl FUN_1000e8c5(uint param_1)

{
  DWORD *pDVar1;
  uint *puVar2;
  int iVar3;
  
  pDVar1 = FUN_1000e941();
  iVar3 = 0;
  *pDVar1 = param_1;
  puVar2 = &DAT_10021238;
  do {
    if (param_1 == *puVar2) {
      pDVar1 = FUN_1000e938();
      *pDVar1 = *(DWORD *)(iVar3 * 8 + 0x1002123c);
      return;
    }
    puVar2 = puVar2 + 2;
    iVar3 = iVar3 + 1;
  } while (puVar2 < &DAT_100213a0);
  if ((0x12 < param_1) && (param_1 < 0x25)) {
    pDVar1 = FUN_1000e938();
    *pDVar1 = 0xd;
    return;
  }
  if ((0xbb < param_1) && (param_1 < 0xcb)) {
    pDVar1 = FUN_1000e938();
    *pDVar1 = 8;
    return;
  }
  pDVar1 = FUN_1000e938();
  *pDVar1 = 0x16;
  return;
}

