/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040297d thunk_FUN_00496250
 * Signature and identifiers may be inferred. Body: 0040297d-00402981
 * Decompiler message: 
 */

undefined4 * thunk_FUN_00496250(int param_1,undefined4 param_2)

{
  byte *pbVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  uVar3 = 0;
  if ((&DAT_005b4be4)[param_1 * 0x14] != 0) {
    pbVar1 = (byte *)((&DAT_005b4bec)[param_1 * 0x14] + 0x3f);
    do {
      if ((*pbVar1 & 2) != 0) break;
      uVar3 = uVar3 + 1;
      pbVar1 = pbVar1 + 0x40;
    } while (uVar3 < (uint)(&DAT_005b4be4)[param_1 * 0x14]);
  }
  if (*(uint *)(&DAT_005b4be8 + param_1 * 0x50) <= uVar3) {
    thunk_FUN_0042ec60(s_pb_Insert____Too_many_prtbillboa_004de8b4);
  }
  if (uVar3 == (&DAT_005b4be4)[param_1 * 0x14]) {
    (&DAT_005b4be4)[param_1 * 0x14] = (&DAT_005b4be4)[param_1 * 0x14] + 1;
  }
  puVar4 = (undefined4 *)(uVar3 * 0x40 + (&DAT_005b4bec)[param_1 * 0x14]);
  puVar5 = puVar4;
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  puVar4[6] = param_2;
  puVar4[0xb] = 0x3f800000;
  puVar4[0xc] = 0x3f800000;
  *(undefined1 *)((int)puVar4 + 0x3e) = 1;
  *(byte *)((int)puVar4 + 0x3f) = *(byte *)((int)puVar4 + 0x3f) | 1;
  puVar4[0xd] = 0xffffffff;
  puVar4[9] = 0;
  puVar4[10] = 0;
  return puVar4;
}

