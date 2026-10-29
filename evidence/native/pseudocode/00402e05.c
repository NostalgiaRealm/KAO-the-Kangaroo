// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402e05

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_004a3520(float *param_1,float param_2,float param_3,int param_4,float param_5,
                      float *param_6,float *param_7)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fStack_8;
  int iStack_4;
  
  fStack_8 = *param_1;
  iStack_4 = 0;
  while (((fStack_8 <= param_2 && (_DAT_004c7084 < param_5)) ||
         ((param_2 <= fStack_8 && (param_5 < _DAT_004c7084))))) {
    DAT_0061a514 = DAT_0061a514 + param_3;
    if ((DAT_0061a514 <= (float)_DAT_004c7280) && (param_3 < _DAT_004c7084)) {
      if (DAT_0061a510 == 0) {
        DAT_0061a510 = *(uint *)(&DAT_0061a410 + param_4 * 4);
      }
      DAT_0061a514 = DAT_0061a514 + (float)_DAT_004c7070;
      DAT_0061a510 = DAT_0061a510 - 1;
    }
    if (((float)_DAT_004c7070 <= DAT_0061a514) && (_DAT_004c7084 < param_3)) {
      DAT_0061a510 = (DAT_0061a510 + 1) % *(uint *)(&DAT_0061a410 + param_4 * 4);
      DAT_0061a514 = 0.0;
    }
    thunk_FUN_004a33c0(param_6,&DAT_005f6410 +
                               (((int)DAT_0061a510 % *(int *)(&DAT_0061a410 + param_4 * 4)) * 0x40 +
                               param_4) * 0x24,
                       &DAT_005f6410 +
                       (((int)(DAT_0061a510 + 1) % *(int *)(&DAT_0061a410 + param_4 * 4)) * 0x40 +
                       param_4) * 0x24,DAT_0061a514);
    param_6[1] = param_7[1];
    fVar1 = *param_7;
    fVar2 = *param_6;
    fVar3 = param_7[1];
    fVar4 = param_6[1];
    fVar5 = param_7[2];
    fVar6 = param_6[2];
    *param_7 = *param_6;
    param_7[1] = param_6[1];
    iStack_4 = iStack_4 + 1;
    param_7[2] = param_6[2];
    fStack_8 = SQRT((fVar3 - fVar4) * (fVar3 - fVar4) +
                    (fVar5 - fVar6) * (fVar5 - fVar6) + (fVar1 - fVar2) * (fVar1 - fVar2)) * param_5
               + fStack_8;
  }
  *param_1 = fStack_8;
  return iStack_4;
}


