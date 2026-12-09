/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10001280 interface_table_entry_10001280
 * Signature and identifiers may be inferred. Body: 10001280-100012e7
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void interface_table_entry_10001280(void)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  undefined4 *puVar4;
  char acStack_114 [276];
  
  pcVar3 = acStack_114;
  for (iVar2 = 0x45; iVar2 != 0; iVar2 = iVar2 + -1) {
    pcVar3[0] = '\0';
    pcVar3[1] = '\0';
    pcVar3[2] = '\0';
    pcVar3[3] = '\0';
    pcVar3 = pcVar3 + 4;
  }
  FUN_100012f0(acStack_114);
  FUN_100013e0();
  iVar2 = 0;
  do {
    if ((*(char *)((int)&DAT_1000a430 + iVar2) == '\0') &&
       (iVar1 = iVar2, acStack_114[iVar2] != '\0')) break;
    iVar2 = iVar2 + 1;
    iVar1 = _DAT_1000a42c;
  } while (iVar2 < 0x114);
  _DAT_1000a42c = iVar1;
  pcVar3 = acStack_114;
  puVar4 = &DAT_1000a430;
  for (iVar2 = 0x45; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *(undefined4 *)pcVar3;
    pcVar3 = pcVar3 + 4;
    puVar4 = puVar4 + 1;
  }
  return;
}

