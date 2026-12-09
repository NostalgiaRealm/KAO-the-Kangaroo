/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004c0b8f FUN_004c0b8f
 * Signature and identifiers may be inferred. Body: 004c0b8f-004c0d74
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 FUN_004c0b8f(double param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  float10 fVar3;
  double dVar4;
  undefined4 uVar5;
  int local_8;
  
  uVar1 = FUN_004bc57b(0x133f,0xffff);
  uVar5 = (undefined4)((ulonglong)param_1 >> 0x20);
  if ((param_1._6_2_ & 0x7ff0) == 0x7ff0) {
    iVar2 = FUN_004bc443(SUB84(param_1,0),uVar5);
    if (0 < iVar2) {
      if (iVar2 < 3) goto LAB_004c0c34;
      if (iVar2 == 3) {
        fVar3 = (float10)FUN_004bbc3e();
        return fVar3;
      }
    }
    dVar4 = param_1 + 1.0;
    uVar5 = 8;
  }
  else {
    if (param_1 == 0.0) {
LAB_004c0c34:
      FUN_004bc57b(uVar1,0xffff);
      return (float10)param_1;
    }
    fVar3 = (float10)FUN_004bc49d(SUB84(param_1,0),uVar5,&local_8);
    dVar4 = (double)fVar3;
    local_8 = param_2 + local_8;
    if (local_8 < 0xa01) {
      if (local_8 < 0x401) {
        if (local_8 < -0x9fd) {
          dVar4 = 0.0;
        }
        else {
          if (-0x3fe < local_8) {
            fVar3 = (float10)FUN_004bc3b6(dVar4,local_8);
            FUN_004bc57b(uVar1,0xffff);
            return (float10)(double)fVar3;
          }
          fVar3 = (float10)FUN_004bc3b6(dVar4,local_8 + 0x600);
          dVar4 = (double)fVar3;
        }
        uVar5 = 0x12;
        goto LAB_004c0d49;
      }
      fVar3 = (float10)FUN_004bc3b6(dVar4,local_8 + -0x600);
      dVar4 = (double)fVar3;
    }
    else {
      dVar4 = __copysign(_DAT_004e2f88,dVar4);
    }
    uVar5 = 0x11;
  }
LAB_004c0d49:
  fVar3 = (float10)FUN_004bbd35(uVar5,0x19,param_1,(double)param_2,dVar4,uVar1);
  return fVar3;
}

