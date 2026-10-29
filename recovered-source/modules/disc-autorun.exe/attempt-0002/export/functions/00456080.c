/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456080 FUN_00456080
 * Signature and identifiers may be inferred. Body: 00456080-004560ce
 * Decompiler message: 
 */

void FUN_00456080(int *param_1,int *param_2)

{
  int *piVar1;
  
  piVar1 = (int *)FUN_00455ddc((int)param_1,(int)param_2,'\x01',(*(byte *)(param_1 + 8) & 0x10) == 0
                              );
  if (param_2 == piVar1) {
    piVar1 = (int *)0x0;
  }
  FUN_00455908((int)param_2,'\0');
  param_2[0x7d] = 0;
  FUN_0040f9f8((int *)param_1[0x90],(int)param_2);
  FUN_00456124(param_1,piVar1);
  return;
}

