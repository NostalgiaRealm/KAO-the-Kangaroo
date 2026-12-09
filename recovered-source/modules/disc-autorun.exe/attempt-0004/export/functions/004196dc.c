/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004196dc reviewed_launcher_004196dc
 * Signature and identifiers may be inferred. Body: 004196dc-00419723
 * Decompiler message: 
 */

void reviewed_launcher_004196dc(int *param_1,undefined *param_2)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_18;
  undefined1 *puStackY_14;
  
  puStackY_14 = (undefined1 *)0x4196f3;
  piVar1 = FUN_004115a4((int *)&PTR_FUN_0040e6bc,'\x01',param_2,0x20);
  puStackY_14 = &LAB_00419724;
  uStackY_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_18;
  (**(code **)(*param_1 + 0x50))(param_1,piVar1);
  *in_FS_OFFSET = uStackY_18;
  puStackY_14 = (undefined1 *)0x419723;
  FUN_00402e44(piVar1);
  return;
}

