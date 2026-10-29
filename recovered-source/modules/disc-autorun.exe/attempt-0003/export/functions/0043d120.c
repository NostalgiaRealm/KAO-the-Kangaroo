/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043d120 FUN_0043d120
 * Signature and identifiers may be inferred. Body: 0043d120-0043d197
 * Decompiler message: 
 */

void FUN_0043d120(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_0043756c_00436db4);
  if ((char)uVar1 == '\0') {
    FUN_0040ff54(param_1,param_2);
  }
  else {
    FUN_004376a8(param_2,CONCAT31((int3)((uint)extraout_EDX >> 8),
                                  *(undefined1 *)((int)param_1 + 0x2d)));
    FUN_00437700(param_2,param_1[0x12]);
    FUN_00437758(param_2,(uint *)param_1[0x13]);
    FUN_004377c0(param_2,param_1[0xd]);
    FUN_004375e8(param_2,(uint *)param_1[9]);
    FUN_00437874(param_2,CONCAT31((int3)((uint)extraout_EDX_00 >> 8),
                                  *(undefined1 *)((int)param_1 + 0x32)));
    (**(code **)(*param_2 + 0x34))();
  }
  return;
}

