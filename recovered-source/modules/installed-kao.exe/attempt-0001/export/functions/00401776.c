/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401776 thunk_FUN_0049ca50
 * Signature and identifiers may be inferred. Body: 00401776-0040177a
 * Decompiler message: 
 */

void thunk_FUN_0049ca50(undefined4 param_1)

{
  int iVar1;
  int in_stack_00000020;
  undefined4 in_stack_00000028;
  undefined4 in_stack_00000030;
  undefined4 uStack_24;
  int iStack_20;
  int iStack_1c;
  ushort uStack_18;
  ushort uStack_16;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined1 *puStack_4;
  
  puStack_4 = (undefined1 *)&uStack_24;
  if (DAT_005e3564 == 0) {
    uStack_24 = 0x10001;
    iStack_1c = (uint)(in_stack_00000028._2_2_ >> 3) * in_stack_00000020;
    iStack_20 = in_stack_00000020;
    _uStack_18 = CONCAT22(in_stack_00000028._2_2_,in_stack_00000028._2_2_ >> 3);
    uStack_8 = 0;
    uStack_14 = 0x14;
    uStack_10 = 0x101e8;
    uStack_c = in_stack_00000030;
    iVar1 = (**(code **)(*DAT_005e3560 + 0xc))(DAT_005e3560,&uStack_14,param_1,0);
    if (iVar1 != 0) {
      thunk_FUN_0042ec60(s_Cant_create_sound_buffer___004df1f0);
    }
  }
  return;
}

