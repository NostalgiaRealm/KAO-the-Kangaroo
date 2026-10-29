/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0049c5e0 FUN_0049c5e0
 * Signature and identifiers may be inferred. Body: 0049c5e0-0049c69c
 * Decompiler message: 
 */

undefined4 FUN_0049c5e0(int param_1,uint param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  int *piStack_38;
  undefined4 *puStack_34;
  undefined4 *puStack_30;
  undefined4 uStack_2c;
  undefined2 local_28;
  undefined2 local_26;
  int local_24;
  int local_20;
  undefined4 local_1c;
  undefined2 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  local_26 = (undefined2)param_1;
  uVar1 = param_1 << ((byte)(param_2 >> 4) & 0x1f);
  local_28 = 1;
  local_18 = 0;
  local_14 = 0x14;
  local_1c = CONCAT22((short)param_2,(short)uVar1);
  local_20 = (uVar1 & 0xffff) * param_3;
  local_c = 0;
  local_24 = param_3;
  local_8 = 0;
  local_4 = 0;
  uStack_2c = 0;
  puStack_34 = &local_14;
  local_10 = 0x4001;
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

