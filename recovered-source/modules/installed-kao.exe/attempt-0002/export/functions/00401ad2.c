/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ad2 thunk_FUN_00496610
 * Signature and identifiers may be inferred. Body: 00401ad2-00401ad6
 * Decompiler message: 
 */

undefined4 * thunk_FUN_00496610(int param_1,int param_2)

{
  byte *pbVar1;
  int iVar2;
  undefined4 *puVar3;
  uint uVar4;
  undefined4 *puVar5;
  
  uVar4 = 0;
  param_1 = param_1 * 0x50;
  if (*(uint *)(&DAT_005b4bfc + param_1) != 0) {
    pbVar1 = (byte *)(*(int *)(&DAT_005b4c04 + param_1) + 0x6d);
    do {
      if ((*pbVar1 & 2) != 0) break;
      uVar4 = uVar4 + 1;
      pbVar1 = pbVar1 + 0x70;
    } while (uVar4 < *(uint *)(&DAT_005b4bfc + param_1));
  }
  if (*(uint *)(&DAT_005b4c00 + param_1) <= uVar4) {
    thunk_FUN_0042ec60(s_pm_Insert____Too_many_prtmeshes__004de908);
  }
  if (uVar4 == *(uint *)(&DAT_005b4bfc + param_1)) {
    *(uint *)(&DAT_005b4bfc + param_1) = *(uint *)(&DAT_005b4bfc + param_1) + 1;
  }
  puVar3 = (undefined4 *)(uVar4 * 0x70 + *(int *)(&DAT_005b4c04 + param_1));
  puVar5 = puVar3;
  for (iVar2 = 0x1c; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  puVar3[6] = 0xffffffff;
  *puVar3 = &DAT_005b45d8 + param_2 * 0xc0;
  *(undefined1 *)(puVar3 + 0x1b) = 1;
  puVar3[8] = 0x3f800000;
  *(byte *)((int)puVar3 + 0x6d) = *(byte *)((int)puVar3 + 0x6d) & 0xbf | 1;
  return puVar3;
}

