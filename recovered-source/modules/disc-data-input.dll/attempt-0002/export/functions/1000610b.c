/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000610b FUN_1000610b
 * Signature and identifiers may be inferred. Body: 1000610b-1000617d
 * Decompiler message: 
 */

void __cdecl FUN_1000610b(uint param_1)

{
  DWORD *pDVar1;
  uint *puVar2;
  int iVar3;
  
  pDVar1 = FUN_10006187();
  iVar3 = 0;
  *pDVar1 = param_1;
  puVar2 = &DAT_100099e0;
  do {
    if (param_1 == *puVar2) {
      pDVar1 = FUN_1000617e();
      *pDVar1 = *(DWORD *)(iVar3 * 8 + 0x100099e4);
      return;
    }
    puVar2 = puVar2 + 2;
    iVar3 = iVar3 + 1;
  } while ((int)puVar2 < 0x10009b48);
  if ((0x12 < param_1) && (param_1 < 0x25)) {
    pDVar1 = FUN_1000617e();
    *pDVar1 = 0xd;
    return;
  }
  if ((0xbb < param_1) && (param_1 < 0xcb)) {
    pDVar1 = FUN_1000617e();
    *pDVar1 = 8;
    return;
  }
  pDVar1 = FUN_1000617e();
  *pDVar1 = 0x16;
  return;
}

