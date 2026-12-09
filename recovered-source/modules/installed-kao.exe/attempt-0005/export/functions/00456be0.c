/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00456be0 FUN_00456be0
 * Signature and identifiers may be inferred. Body: 00456be0-00456d9f
 * Decompiler message: 
 */

void FUN_00456be0(uint param_1,undefined4 param_2)

{
  uint *puVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int local_8;
  uint local_4;
  
  uVar2 = param_1;
  thunk_FUN_0049a830(&local_8,8,param_1,0x403,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  if (local_8 != DAT_004d5cdc) {
    thunk_FUN_0042ec60(s__s__invalid_eventzones_magic__004d5cb8,param_2);
  }
  DAT_00635758 = local_4;
  DAT_0063575c = thunk_FUN_0049a540(local_4 * 0x4c,0x407,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814
                                   );
  iVar6 = 0;
  param_1 = 0;
  if (DAT_00635758 != 0) {
    do {
      iVar5 = iVar6 + DAT_0063575c;
      thunk_FUN_0049a830(iVar5,0x20,uVar2,0x40a,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830(iVar5 + 0x20,0xc,uVar2,0x40b,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830(iVar5 + 0x2c,0xc,uVar2,0x40c,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830(iVar5 + 0x38,4,uVar2,0x40d,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      puVar1 = (uint *)(iVar5 + 0x40);
      thunk_FUN_0049a830(puVar1,4,uVar2,0x40e,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      *(undefined1 *)(iVar5 + 0x48) = 1;
      *(undefined1 *)(iVar5 + 0x49) = 0;
      iVar3 = FUN_004c0fb0(iVar5,s_zone_nojump_004d5ca8,0xb);
      if (iVar3 == 0) {
        uVar4 = *puVar1 | 0x20;
      }
      else {
        uVar4 = *puVar1 & 0xffffffdf;
      }
      *puVar1 = uVar4;
      iVar3 = FUN_004c0fb0(iVar5,s_zone_kill_004d5c9c,9);
      if (iVar3 == 0) {
        uVar4 = *puVar1 | 0x40;
      }
      else {
        uVar4 = *puVar1 & 0xffffffbf;
      }
      *puVar1 = uVar4;
      iVar3 = FUN_004c0fb0(iVar5,s_zone_nochkpnt_004d5c8c,0xd);
      if (iVar3 == 0) {
        uVar4 = *puVar1 | 0x80;
      }
      else {
        uVar4 = *puVar1 & 0xffffff7f;
      }
      *puVar1 = uVar4;
      iVar3 = FUN_004c0fb0(iVar5,s_zone_hole_004d5c80,9);
      if (iVar3 == 0) {
        uVar4 = *puVar1 | 0x100;
      }
      else {
        uVar4 = *puVar1 & 0xfffffeff;
      }
      *puVar1 = uVar4;
      iVar5 = FUN_004c0fb0(iVar5,s_zone_kill2_004d5c70,10);
      if (iVar5 == 0) {
        uVar4 = *puVar1 | 0x200;
      }
      else {
        uVar4 = *puVar1 & 0xfffffdff;
      }
      *puVar1 = uVar4;
      param_1 = param_1 + 1;
      iVar6 = iVar6 + 0x4c;
    } while (param_1 < DAT_00635758);
  }
  return;
}

