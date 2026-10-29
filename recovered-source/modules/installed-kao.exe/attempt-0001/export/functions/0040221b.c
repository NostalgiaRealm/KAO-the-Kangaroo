/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040221b thunk_FUN_0049c6d0
 * Signature and identifiers may be inferred. Body: 0040221b-0040221f
 * Decompiler message: 
 */

void thunk_FUN_0049c6d0(undefined4 param_1,int *param_2)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined1 *puStack_50;
  undefined4 *puStack_4c;
  char *pcStack_48;
  int *piStack_44;
  undefined2 uStack_40;
  undefined2 uStack_3e;
  int iStack_3c;
  int iStack_38;
  undefined4 *puStack_34;
  uint uStack_30;
  
  if (*param_2 == 0) {
    DAT_005e3564 = 1;
    return;
  }
  uStack_30 = 0;
  puStack_34 = &DAT_005e3560;
  iStack_38 = *(int *)(&DAT_005e3420 + *param_2 * 0x14);
  iStack_3c = 0x49c704;
  iVar1 = FUN_004b1bfc();
  if (iVar1 != 0) {
    DAT_005e3564 = 1;
    *param_2 = 0;
    return;
  }
  iStack_3c = 2;
  piStack_44 = DAT_005e3560;
  pcStack_48 = (char *)0x49c72f;
  iVar1 = (**(code **)(*DAT_005e3560 + 0x18))();
  if (iVar1 != 0) {
    pcStack_48 = s_Couldnt_set_cooperative_level_fo_004df14c;
    puStack_4c = (undefined4 *)0x49c73d;
    thunk_FUN_0042ec60();
  }
  uVar2 = param_2[1] << ((byte)((uint)param_2[3] >> 4) & 0x1f);
  pcStack_48 = (char *)0x0;
  _uStack_40 = CONCAT22((short)param_2[1],1);
  uStack_30 = uStack_30 & 0xffff0000;
  puStack_4c = &DAT_005ccf90;
  puStack_34 = (undefined4 *)CONCAT22((short)param_2[3],(short)uVar2);
  iStack_3c = param_2[2];
  iStack_38 = (uVar2 & 0xffff) * iStack_3c;
  puStack_50 = &stack0xffffffd4;
  iVar1 = (**(code **)(*DAT_005e3560 + 0xc))(DAT_005e3560);
  if (iVar1 != 0) {
    thunk_FUN_0042ec60(s_Cant_create_primary_sound_buffer_004df108);
  }
  iVar1 = (**(code **)(*DAT_005ccf90 + 0x38))(DAT_005ccf90,&puStack_50);
  if (iVar1 != 0) {
    thunk_FUN_0042ec60(s__Cant_set_required_sound_buffer_f_004df0d7 + 1);
  }
  if (DAT_005e3564 == 0) {
    iVar1 = (**(code **)(*DAT_005ccf90 + 0x30))(DAT_005ccf90,0,0,1);
    if (iVar1 != 0) {
      thunk_FUN_0042ec60(s_Cant_play_sbuffer___004df134);
    }
  }
  puVar3 = &DAT_005cd418;
  for (iVar1 = 0x5800; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  piVar4 = &DAT_005ccf78;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *piVar4 = *param_2;
    param_2 = param_2 + 1;
    piVar4 = piVar4 + 1;
  }
  return;
}

