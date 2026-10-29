/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0049c940 FUN_0049c940
 * Signature and identifiers may be inferred. Body: 0049c940-0049ca01
 * Decompiler message: 
 */

void FUN_0049c940(undefined4 param_1)

{
  int iVar1;
  int in_stack_00000020;
  undefined4 in_stack_00000028;
  undefined4 in_stack_00000030;
  undefined4 local_24;
  int local_20;
  int local_1c;
  ushort local_18;
  ushort uStack_16;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined1 *local_4;
  
  local_4 = (undefined1 *)&local_24;
  if (DAT_005e3564 == 0) {
    local_24 = 0x10001;
    local_1c = (uint)(in_stack_00000028._2_2_ >> 3) * in_stack_00000020;
    local_20 = in_stack_00000020;
    _local_18 = CONCAT22(in_stack_00000028._2_2_,in_stack_00000028._2_2_ >> 3);
    local_8 = 0;
    local_14 = 0x14;
    local_10 = 0xea;
    local_c = in_stack_00000030;
    iVar1 = (**(code **)(*DAT_005e3560 + 0xc))(DAT_005e3560,&local_14,param_1,0);
    if (iVar1 != 0) {
      thunk_FUN_0042ec60(s_Cant_create_sound_buffer___004df1f0);
    }
  }
  return;
}

