/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044400c reviewed_launcher_0044400c
 * Signature and identifiers may be inferred. Body: 0044400c-00444076
 * Decompiler message: 
 */

void reviewed_launcher_0044400c
               (int param_1,int param_2,undefined4 param_3,code *param_4,undefined4 param_5)

{
  char cVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  FUN_00432928(param_1,param_2,param_3,param_4,param_5);
  if (param_1 == param_2) {
    uStack_c = FUN_00414904(param_1);
    if (-1 < uStack_c + -1) {
      uStack_8 = 0;
      do {
        piVar2 = (int *)FUN_004148d8(param_1,uStack_8);
        cVar1 = FUN_00403020(piVar2,extraout_EDX,extraout_ECX);
        if (cVar1 == '\0') {
          (*param_4)(param_5,piVar2);
        }
        uStack_8 = uStack_8 + 1;
        uStack_c = uStack_c + -1;
      } while (uStack_c != 0);
    }
  }
  return;
}

