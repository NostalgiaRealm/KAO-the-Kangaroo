// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004bc807

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_004bc807(int param_1,int param_2,double param_3,double *param_4)

{
  double dVar1;
  double dVar2;
  int iVar3;
  
  dVar1 = (double)CONCAT44(param_2,param_1);
  if ((double)CONCAT44(param_2,param_1) < _DAT_004c7280) {
    dVar1 = -dVar1;
  }
  dVar2 = _DAT_004e2f88;
  if (param_3._4_4_ == 0x7ff00000) {
    if (param_3._0_4_ != 0) {
LAB_004bc892:
      if (param_2 == 0x7ff00000) {
        if (param_1 != 0) {
          return 0;
        }
        if (_DAT_004c7280 < param_3) goto LAB_004bc92d;
        if (param_3 < _DAT_004c7280) goto LAB_004bc8c4;
      }
      else {
        if (param_2 != -0x100000) {
          return 0;
        }
        if (param_1 != 0) {
          return 0;
        }
        iVar3 = FUN_004bc937(param_3);
        if (_DAT_004c7280 < param_3) {
          dVar2 = _DAT_004e2f88;
          if (iVar3 == 1) {
            dVar2 = -_DAT_004e2f88;
          }
          goto LAB_004bc92d;
        }
        if (param_3 < _DAT_004c7280) {
          dVar2 = _DAT_004e2fa8;
          if (iVar3 != 1) {
            dVar2 = 0.0;
          }
          goto LAB_004bc92d;
        }
      }
      dVar2 = 1.0;
      goto LAB_004bc92d;
    }
    if (_DAT_004c7070 < dVar1) goto LAB_004bc92d;
    if (_DAT_004c7070 <= dVar1) {
LAB_004bc857:
      *param_4 = _DAT_004e2f90;
      return 1;
    }
  }
  else {
    if ((param_3._4_4_ != -0x100000) || (param_3._0_4_ != 0)) goto LAB_004bc892;
    if (dVar1 <= _DAT_004c7070) {
      if (_DAT_004c7070 <= dVar1) goto LAB_004bc857;
      goto LAB_004bc92d;
    }
  }
LAB_004bc8c4:
  dVar2 = 0.0;
LAB_004bc92d:
  *param_4 = dVar2;
  return 0;
}


