/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bbc9d FUN_004bbc9d
 * Signature and identifiers may be inferred. Body: 004bbc9d-004bbd34
 * Decompiler message: 
 */

float10 FUN_004bbc9d(undefined4 param_1,undefined4 param_2,undefined8 param_3,double param_4,
                    undefined4 param_5)

{
  int iVar1;
  float10 fVar2;
  
  iVar1 = FUN_004bc08d(param_1,&param_4,param_5);
  if (iVar1 == 0) {
    FUN_004bbdda();
  }
  iVar1 = FUN_004bc377(param_1);
  if ((DAT_004e33e8 == 0) && (iVar1 != 0)) {
    fVar2 = (float10)FUN_004bc2a4(iVar1,param_2,param_3,0,param_4,param_5);
    return fVar2;
  }
  FUN_004bc32c(iVar1);
  FUN_004bc57b();
  return (float10)param_4;
}

