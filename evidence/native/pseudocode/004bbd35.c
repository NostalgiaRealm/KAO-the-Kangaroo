// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004bbd35

float10 FUN_004bbd35(undefined4 param_1,undefined4 param_2,undefined8 param_3,undefined8 param_4,
                    double param_5,undefined4 param_6)

{
  int iVar1;
  float10 fVar2;
  
  iVar1 = FUN_004bc08d(param_1,&param_5,param_6);
  if (iVar1 == 0) {
    FUN_004bbdda();
  }
  iVar1 = FUN_004bc377(param_1);
  if ((DAT_004e33e8 == 0) && (iVar1 != 0)) {
    fVar2 = (float10)FUN_004bc2a4(iVar1,param_2,param_3,param_4,param_5,param_6);
    return fVar2;
  }
  FUN_004bc32c(iVar1);
  FUN_004bc57b();
  return (float10)param_5;
}


