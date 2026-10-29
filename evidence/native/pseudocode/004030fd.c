// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004030fd

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0040c800(int param_1)

{
  char cVar1;
  float fVar2;
  uint uVar3;
  char *pcVar4;
  bool bVar5;
  float10 fVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int iStack_24;
  double dStack_20;
  
  DAT_00513c34 = param_1;
  bVar5 = DAT_0051f444 != 0;
  if (bVar5) {
    DAT_0051f444 = DAT_0051f444 + -1;
  }
  DAT_0051f448 = (uint)bVar5;
  iStack_24 = 0;
  if (0 < DAT_00513c30) {
    pcVar4 = &DAT_00513ca0;
    do {
      if (DAT_0051f448 == 0) {
LAB_0040c884:
        if ((*pcVar4 == '\x01') || (*pcVar4 == '\x03')) {
          uVar8 = *(undefined4 *)(pcVar4 + 0x20);
          uVar7 = *(undefined4 *)(pcVar4 + 0x1c);
        }
        else {
          uVar8 = 0;
          uVar7 = 0xffffffff;
        }
        thunk_FUN_0043ca00(iStack_24,uVar7,uVar8);
        if ((*(uint *)(pcVar4 + 0xe0) & 0x20) == 0) {
          if ((((DAT_0055acf8 == 0) ||
               (SQRT((*(float *)(pcVar4 + -0x58) - DAT_00578d24) *
                     (*(float *)(pcVar4 + -0x58) - DAT_00578d24) +
                     (DAT_00578d28 - DAT_00578d28) * (DAT_00578d28 - DAT_00578d28) +
                     (*(float *)(pcVar4 + -0x50) - DAT_00578d2c) *
                     (*(float *)(pcVar4 + -0x50) - DAT_00578d2c)) <=
                (float)DAT_0055b1c8 * (float)_DAT_004c7310)) || (DAT_0055b07c == 0)) &&
             ((*(uint *)(pcVar4 + 0xe0) & 2) != 0)) {
            DAT_0051f450 = DAT_0051f450 + 1;
            thunk_FUN_004a3ca0(*(undefined4 *)(pcVar4 + 0x1c),*(undefined4 *)(pcVar4 + 0x20));
            fVar2 = *(float *)(pcVar4 + -0x3c) + (float)_DAT_004c7098;
            if (_DAT_004c7084 <= fVar2) {
              if (_DAT_004c7094 <= fVar2) {
                if ((float)_DAT_004c70f8 <= fVar2) {
                  if ((float10)_DAT_004c7200 <= (float10)fVar2) goto LAB_0040ca1a;
                  fVar6 = (float10)fVar2 - (float10)_DAT_004c70f8;
                }
                else {
                  fVar6 = (float10)fVar2 - (float10)_DAT_004c7098;
                }
              }
              else {
                fVar6 = (float10)fVar2;
              }
            }
            else if (fVar2 < (float)_DAT_004c7220) {
              if ((float10)fVar2 < (float10)_DAT_004c7210) {
LAB_0040ca1a:
                dStack_20 = (double)fVar2;
                thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,dStack_20);
                fVar6 = (float10)FUN_004b314a();
              }
              else {
                fVar6 = (float10)fVar2 + (float10)_DAT_004c70f8;
              }
            }
            else {
              fVar6 = (float10)fVar2 + (float10)_DAT_004c7098;
            }
            *(float *)(pcVar4 + -0x3c) = (float)fVar6;
            uVar3 = *(int *)(pcVar4 + 200) + 1U & 0x800003ff;
            if ((int)uVar3 < 0) {
              uVar3 = (uVar3 - 1 | 0xfffffc00) + 1;
            }
            *(uint *)(pcVar4 + 200) = uVar3;
            thunk_FUN_0040b420(pcVar4 + -0x60,iStack_24,param_1);
            if (param_1 == 0) {
              thunk_FUN_00408430(pcVar4 + -0x60);
            }
            thunk_FUN_004a3cd0(pcVar4 + 0x1c,pcVar4 + 0x20);
          }
          if ((pcVar4[0xe0] & 1U) == 0) {
            thunk_FUN_0043bdf0(*(undefined4 *)(pcVar4 + -0x5c),*(uint *)(pcVar4 + 0x104) & 0xffffff)
            ;
            uVar8 = 0;
          }
          else {
            if (*(int *)(pcVar4 + 0xe4) < 0xf5) {
              *(int *)(pcVar4 + 0xe4) = *(int *)(pcVar4 + 0xe4) + 8;
            }
            else {
              pcVar4[0xe4] = -1;
              pcVar4[0xe5] = '\0';
              pcVar4[0xe6] = '\0';
              pcVar4[0xe7] = '\0';
            }
            thunk_FUN_0043bdf0(*(undefined4 *)(pcVar4 + -0x5c),
                               *(uint *)(pcVar4 + 0x104) & 0xffffff |
                               *(int *)(pcVar4 + 0xe4) << 0x18);
            uVar8 = 1;
          }
          thunk_FUN_0043c5d0(*(undefined4 *)(pcVar4 + -0x5c),uVar8);
          if (((((*(int *)(pcVar4 + -0x30) == *(int *)(pcVar4 + 0x180)) ||
                (*(int *)(pcVar4 + 0x180) == -2)) && (cVar1 = *pcVar4, cVar1 != '\x06')) &&
              ((cVar1 != '\x05' && (cVar1 != -1)))) &&
             (((*(uint *)(pcVar4 + 0xe0) & 1) != 0 && ((*(uint *)(pcVar4 + 0xe0) & 2) != 0)))) {
            if (*(int *)(pcVar4 + 0x114) != -1) {
              thunk_FUN_0043cac0(*(undefined4 *)(pcVar4 + -0x5c));
            }
          }
          else if (*(int *)(pcVar4 + 0x114) != -1) {
            thunk_FUN_0043ca30(*(undefined4 *)(pcVar4 + -0x5c));
          }
          thunk_FUN_00421560(pcVar4 + -0x60);
        }
      }
      else {
        if (*(int *)(pcVar4 + 0x188) != 0) {
          thunk_FUN_0040c6a0(pcVar4 + -0x60);
        }
        cVar1 = *pcVar4;
        if ((((cVar1 == '\x05') || (cVar1 == -1)) || (cVar1 == '\x06')) ||
           (*(int *)(pcVar4 + 0x188) == 0)) goto LAB_0040c884;
      }
      iStack_24 = iStack_24 + 1;
      pcVar4 = pcVar4 + 0x2e0;
    } while (iStack_24 < DAT_00513c30);
  }
  _DAT_00513bd4 = DAT_00578d24;
  _DAT_00513bd8 = DAT_00578d28;
  _DAT_00513bdc = DAT_00578d2c;
  return;
}


