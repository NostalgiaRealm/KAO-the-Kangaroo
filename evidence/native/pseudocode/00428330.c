// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00428330

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float * FUN_00428330(undefined4 param_1,float param_2,int param_3)

{
  float fVar1;
  int iVar2;
  float *pfVar3;
  int iVar4;
  float *pfVar5;
  
  if (param_3 == 0) {
    iVar2 = thunk_FUN_00425240(&DAT_00523ef8,1,param_1,param_2,3);
    pfVar5 = (float *)(-(uint)(iVar2 != 0) & 0x523ef8);
  }
  else {
    iVar2 = thunk_FUN_00425240(&DAT_00523ef8,0x40,param_1,param_2,3);
    if (iVar2 == 0) {
      DAT_00523ef0 = 1;
      return (float *)0x0;
    }
    pfVar5 = (float *)&DAT_00523ef8;
    iVar4 = 0;
    param_2 = -3.37e+38;
    pfVar3 = (float *)&DAT_00523ef8;
    if (0 < iVar2) {
      do {
        if ((float)_DAT_004c7440 < ABS(pfVar3[1])) {
          DAT_00523ef0 = 0;
          return pfVar3;
        }
        fVar1 = DAT_005248c0 * *pfVar3 + DAT_005248c4 * pfVar3[1] + DAT_005248c8 * pfVar3[2] +
                pfVar3[3];
        if (param_2 < fVar1) {
          pfVar5 = pfVar3;
          param_2 = fVar1;
        }
        iVar4 = iVar4 + 1;
        pfVar3 = pfVar3 + 9;
      } while (iVar4 < iVar2);
      DAT_00523ef0 = (uint)(pfVar5 == (float *)0x0);
      return pfVar5;
    }
  }
  DAT_00523ef0 = (uint)(pfVar5 == (float *)0x0);
  return pfVar5;
}


