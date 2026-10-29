/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006d6f FUN_10006d6f
 * Signature and identifiers may be inferred. Body: 10006d6f-10006d97
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10006d6f(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_1000aa00;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  DAT_1000a8e0 = 0;
  _DAT_1000a8fc = 0;
  DAT_1000ab04 = 0;
  DAT_1000a8f0 = 0;
  DAT_1000a8f4 = 0;
  DAT_1000a8f8 = 0;
  return;
}

