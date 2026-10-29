/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041c4a0 FUN_0041c4a0
 * Signature and identifiers may be inferred. Body: 0041c4a0-0041c4de
 * Decompiler message: 
 */

int FUN_0041c4a0(int *param_1)

{
  int *piVar1;
  
  if (param_1[9] == 0) {
    FUN_0041c744((int)param_1);
    piVar1 = FUN_0041b2a0((int *)&PTR_FUN_0041b128,'\x01',(int)param_1);
    param_1[9] = (int)piVar1;
    piVar1[0xb] = (int)param_1;
    piVar1[10] = *(int *)(*param_1 + 0x10);
    piVar1[0xd] = (int)param_1;
    piVar1[0xc] = (int)FUN_0041c188;
  }
  return param_1[9];
}

