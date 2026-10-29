/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402086 reviewed_ilt_target_00465b40
 * Signature and identifiers may be inferred. Body: 00402086-0040208a
 * Decompiler message: 
 */

void reviewed_ilt_target_00465b40(void)

{
  undefined2 extraout_var;
  uint uVar1;
  undefined2 extraout_var_00;
  undefined1 auStack_88 [64];
  undefined1 auStack_48 [72];
  
  if (DAT_00566218 != 0) {
    thunk_FUN_0042cad0(auStack_88);
    thunk_FUN_0042d0c0(auStack_88,CONCAT22(extraout_var_00,DAT_005668a4));
    thunk_FUN_0042d230(auStack_88,CONCAT22(extraout_var,DAT_00565a90));
    thunk_FUN_0042cef0(auStack_88,&DAT_00565918);
    thunk_FUN_0042dc00(auStack_48,auStack_88);
    uVar1 = thunk_FUN_00413dd0(&DAT_00566a80,0);
    thunk_FUN_004136d0(&DAT_00566a80,0,(uint)((int)DAT_00566b80 >> 2) % uVar1,0,
                       (((int)DAT_00566b80 >> 2) + 1U) % uVar1,(float)(DAT_00566b80 & 3) * 0.25,
                       auStack_48,0,3);
  }
  return;
}

