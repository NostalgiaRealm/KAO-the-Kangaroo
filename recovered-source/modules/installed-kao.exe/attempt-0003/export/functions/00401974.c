/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401974 thunk_FUN_00496740
 * Signature and identifiers may be inferred. Body: 00401974-00401978
 * Decompiler message: 
 */

undefined4 * thunk_FUN_00496740(int param_1,undefined4 param_2,int param_3,int param_4)

{
  undefined4 *puVar1;
  byte *pbVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  undefined4 *puVar6;
  
  uVar5 = 0;
  param_1 = param_1 * 0x50;
  if (*(uint *)(&DAT_005b4bf0 + param_1) != 0) {
    pbVar2 = (byte *)(*(int *)(&DAT_005b4bf8 + param_1) + 0x21);
    do {
      if ((*pbVar2 & 2) != 0) break;
      uVar5 = uVar5 + 1;
      pbVar2 = pbVar2 + 0x24;
    } while (uVar5 < *(uint *)(&DAT_005b4bf0 + param_1));
  }
  if (*(uint *)(&DAT_005b4bf4 + param_1) <= uVar5) {
    thunk_FUN_0042ec60(s_pe_Insert____Too_many_prteditmes_004de930);
  }
  if (uVar5 == *(uint *)(&DAT_005b4bf0 + param_1)) {
    *(uint *)(&DAT_005b4bf0 + param_1) = *(uint *)(&DAT_005b4bf0 + param_1) + 1;
  }
  puVar1 = (undefined4 *)(*(int *)(&DAT_005b4bf8 + param_1) + uVar5 * 0x24);
  puVar6 = puVar1;
  for (iVar4 = 9; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  *(undefined1 *)(puVar1 + 8) = 1;
  puVar1[3] = param_4;
  puVar1[4] = param_3;
  uVar3 = thunk_FUN_0049a540(param_4 << 4,0x1a6,s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
  puVar1[6] = uVar3;
  uVar3 = thunk_FUN_0049a540(param_4 << 5,0x1a7,s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
  puVar1[7] = uVar3;
  uVar3 = thunk_FUN_0049a540(param_3 << 4,0x1a8,s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
  puVar1[5] = uVar3;
  puVar1[2] = param_2;
  *(byte *)((int)puVar1 + 0x21) = *(byte *)((int)puVar1 + 0x21) | 1;
  return puVar1;
}

