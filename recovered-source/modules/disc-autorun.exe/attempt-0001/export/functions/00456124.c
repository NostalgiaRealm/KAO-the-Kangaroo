/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456124 FUN_00456124
 * Signature and identifiers may be inferred. Body: 00456124-00456169
 * Decompiler message: 
 */

void FUN_00456124(int *param_1,int *param_2)

{
  WPARAM WVar1;
  
  if ((param_2 == (int *)0x0) || (param_1 == (int *)param_2[0x7d])) {
    FUN_00455be0(param_1,param_2);
    if (param_2 == (int *)0x0) {
      FUN_00455020(param_1,0xffffffff);
    }
    else if (param_2 == (int *)param_1[0x91]) {
      WVar1 = FUN_00455784((int)param_2);
      FUN_00455020(param_1,WVar1);
    }
  }
  return;
}

