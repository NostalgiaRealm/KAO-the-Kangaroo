/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401d98 thunk_FUN_0049c5e0
 * Signature and identifiers may be inferred. Body: 00401d98-00401d9c
 * Decompiler message: 
 */

undefined4 thunk_FUN_0049c5e0(int param_1,uint param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  int *piStack_38;
  undefined4 *puStack_34;
  undefined4 *puStack_30;
  undefined4 uStack_2c;
  undefined2 uStack_28;
  undefined2 uStack_26;
  int iStack_24;
  int iStack_20;
  undefined4 uStack_1c;
  undefined2 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_26 = (undefined2)param_1;
  uVar1 = param_1 << ((byte)(param_2 >> 4) & 0x1f);
  uStack_28 = 1;
  uStack_18 = 0;
  uStack_14 = 0x14;
  uStack_1c = CONCAT22((short)param_2,(short)uVar1);
  iStack_20 = (uVar1 & 0xffff) * param_3;
  uStack_c = 0;
  iStack_24 = param_3;
  uStack_8 = 0;
  uStack_4 = 0;
  uStack_2c = 0;
  puStack_34 = &uStack_14;
  uStack_10 = 0x4001;
  puStack_30 = &DAT_005ccf90;
  piStack_38 = DAT_005e3560;
  iVar2 = (**(code **)(*DAT_005e3560 + 0xc))();
  if (iVar2 != 0) {
    thunk_FUN_0042ec60(s_Cant_create_primary_sound_buffer_004df108);
  }
  iVar2 = (**(code **)(*DAT_005ccf90 + 0x38))(DAT_005ccf90,&piStack_38);
  if (iVar2 != 0) {
    thunk_FUN_0042ec60(s__Cant_set_required_sound_buffer_f_004df0d7 + 1);
  }
  return 1;
}

