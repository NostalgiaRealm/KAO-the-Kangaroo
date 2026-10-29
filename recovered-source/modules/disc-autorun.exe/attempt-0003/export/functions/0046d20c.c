/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046d20c reviewed_launcher_0046d20c
 * Signature and identifiers may be inferred. Body: 0046d20c-0046d24d
 * Decompiler message: 
 */

void reviewed_launcher_0046d20c(int *param_1,int *param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int *piVar2;
  
  FUN_0042c188(param_1,param_2,param_3);
  if (param_2 != (int *)0x0) {
    uVar1 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_00432eb8_00440848);
    if ((char)uVar1 == '\0') {
      piVar2 = FUN_0040b074((int *)&DAT_004072f0,'\x01',(undefined4 *)"Please Drop me on a Form");
      FUN_0040359c(piVar2);
    }
    else {
      FUN_00444980((int)param_2,'\0');
    }
  }
  return;
}

