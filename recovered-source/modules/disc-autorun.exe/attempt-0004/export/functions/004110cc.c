/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004110cc reviewed_launcher_004110cc
 * Signature and identifiers may be inferred. Body: 004110cc-00411103
 * Decompiler message: 
 */

undefined4 reviewed_launcher_004110cc(int *param_1,undefined *param_2,undefined4 param_3)

{
  char cVar1;
  undefined4 uStack_c;
  
  uStack_c = param_3;
  if ((char)param_1[6] == '\0') {
    uStack_c = FUN_00410664(param_1,param_2);
  }
  else {
    cVar1 = (**(code **)(*param_1 + 0x78))(param_1,param_2,&uStack_c);
    if (cVar1 == '\0') {
      uStack_c = 0xffffffff;
    }
  }
  return uStack_c;
}

