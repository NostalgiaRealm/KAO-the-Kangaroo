/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004114f8 FUN_004114f8
 * Signature and identifiers may be inferred. Body: 004114f8-00411547
 * Decompiler message: 
 */

void FUN_004114f8(int param_1,int *param_2)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_1c;
  undefined1 *puStackY_18;
  
  puStackY_18 = (undefined1 *)0x411514;
  piVar1 = FUN_00411a48((int *)&PTR_reviewed_launcher_00411ab8_0040ea70,'\x01',param_1,0x1000);
  puStackY_18 = &LAB_00411548;
  uStackY_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_1c;
  FUN_004137c4(piVar1,param_2);
  *in_FS_OFFSET = uStackY_1c;
  puStackY_18 = (undefined1 *)0x411547;
  FUN_00402e44(piVar1);
  return;
}

