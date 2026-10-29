/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455f94 reviewed_launcher_00455f94
 * Signature and identifiers may be inferred. Body: 00455f94-00455fd6
 * Decompiler message: 
 */

void reviewed_launcher_00455f94
               (int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 *param_5)

{
  int iVar1;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  uStack_10 = *param_5;
  uStack_c = param_5[1];
  uStack_8 = param_3;
  iVar1 = FUN_00455f20(param_1,param_2);
  *(bool *)param_4 = iVar1 == 0;
  reviewed_launcher_00430cc4(param_1,param_2,uStack_8,param_4,&uStack_10);
  return;
}

