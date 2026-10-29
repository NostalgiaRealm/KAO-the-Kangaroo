/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bf79e FUN_004bf79e
 * Signature and identifiers may be inferred. Body: 004bf79e-004bf884
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 FUN_004bf79e(undefined4 param_1,undefined4 param_2)

{
  double dVar1;
  undefined4 uVar2;
  int iVar3;
  float10 fVar4;
  undefined4 uVar5;
  int local_8;
  
  uVar2 = FUN_004bc57b(0x133f,0xffff);
  dVar1 = (double)CONCAT26(param_2._2_2_,CONCAT24((undefined2)param_2,param_1));
  if ((param_2._2_2_ & 0x7ff0) == 0x7ff0) {
    iVar3 = FUN_004bc443(param_1,(int)((ulonglong)dVar1 >> 0x20));
    if (0 < iVar3) {
      if (iVar3 < 3) {
        FUN_004bc57b(uVar2,0xffff);
        return (float10)(double)CONCAT26(param_2._2_2_,CONCAT24((undefined2)param_2,param_1));
      }
      if (iVar3 == 3) {
        fVar4 = (float10)FUN_004bbbeb();
        return fVar4;
      }
    }
    dVar1 = (double)CONCAT26(param_2._2_2_,CONCAT24((undefined2)param_2,param_1)) + 1.0;
    uVar5 = 8;
  }
  else {
    if (dVar1 != 0.0) {
      FUN_004bc49d(param_1,(int)(CONCAT26(param_2._2_2_,CONCAT24((undefined2)param_2,param_1)) >>
                                0x20),&local_8);
      FUN_004bc57b(uVar2,0xffff);
      return (float10)(local_8 + -1);
    }
    dVar1 = -_DAT_004e2f88;
    uVar5 = 4;
  }
  fVar4 = (float10)FUN_004bbc9d(uVar5,0x25,
                                CONCAT26(param_2._2_2_,CONCAT24((undefined2)param_2,param_1)),dVar1,
                                uVar2);
  return fVar4;
}

