/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004565e0 FUN_004565e0
 * Signature and identifiers may be inferred. Body: 004565e0-00456620
 * Decompiler message: 
 */

void FUN_004565e0(int *param_1,int param_2)

{
  int *piVar1;
  int aiStack_10 [2];
  
  FUN_0042d674(param_1,param_2);
  FUN_00406df4(*(undefined4 *)(param_2 + 8),aiStack_10);
  piVar1 = (int *)FUN_00456550(param_1,aiStack_10);
  if ((piVar1 != (int *)0x0) && (*(char *)((int)param_1 + 0x20d) == '\0')) {
    FUN_0042c900(piVar1,'\0',-1);
  }
  return;
}

