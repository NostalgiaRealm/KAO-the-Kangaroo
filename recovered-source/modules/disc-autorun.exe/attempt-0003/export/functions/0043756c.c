/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043756c reviewed_launcher_0043756c
 * Signature and identifiers may be inferred. Body: 0043756c-004375e5
 * Decompiler message: 
 */

void reviewed_launcher_0043756c(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined2 extraout_var;
  undefined4 extraout_EDX_01;
  
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_0043756c_00436db4);
  if ((char)uVar1 == '\0') {
    FUN_0040ff54(param_1,param_2);
  }
  else {
    FUN_004375e8(param_2,(uint *)param_1[0x15]);
    FUN_00437650(param_2,CONCAT31((int3)((uint)extraout_EDX >> 8),(char)param_1[0x16]));
    FUN_004376a8(param_2,CONCAT31((int3)((uint)extraout_EDX_00 >> 8),
                                  *(undefined1 *)((int)param_1 + 0x59)));
    FUN_00437700(param_2,param_1[0x17]);
    FUN_00437758(param_2,(uint *)param_1[0x18]);
    FUN_004377c0(param_2,param_1[0x19]);
    FUN_00437818(param_2,CONCAT22(extraout_var,(short)param_1[0x1a]));
    FUN_00437874(param_2,CONCAT31((int3)((uint)extraout_EDX_01 >> 8),
                                  *(undefined1 *)((int)param_1 + 0x6a)));
  }
  return;
}

