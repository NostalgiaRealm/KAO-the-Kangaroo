/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402da1 thunk_FUN_00496020
 * Signature and identifiers may be inferred. Body: 00402da1-00402da5
 * Decompiler message: 
 */

undefined4 * thunk_FUN_00496020(int param_1)

{
  undefined4 *puVar1;
  byte *pbVar2;
  int iVar3;
  uint *puVar4;
  uint uVar5;
  undefined4 *puVar6;
  
  uVar5 = 0;
  puVar4 = &DAT_005b4bd8 + param_1 * 0x14;
  if (*puVar4 != 0) {
    pbVar2 = (byte *)((&DAT_005b4be0)[param_1 * 0x14] + 0x21);
    do {
      if ((*pbVar2 & 2) != 0) break;
      uVar5 = uVar5 + 1;
      pbVar2 = pbVar2 + 0x24;
    } while (uVar5 < *puVar4);
  }
  if (*(uint *)(&DAT_005b4bdc + param_1 * 0x50) <= uVar5) {
    thunk_FUN_0042ec60(s_pl_Insert____Too_many_prtlines__004de85c);
  }
  if (uVar5 == *puVar4) {
    *puVar4 = *puVar4 + 1;
  }
  puVar1 = (undefined4 *)((&DAT_005b4be0)[param_1 * 0x14] + uVar5 * 0x24);
  puVar6 = puVar1;
  for (iVar3 = 9; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  puVar1[6] = 0xffffffff;
  puVar1[7] = 0xffffffff;
  *(undefined1 *)(puVar1 + 8) = 1;
  *(byte *)((int)puVar1 + 0x21) = *(byte *)((int)puVar1 + 0x21) | 1;
  return puVar1;
}

