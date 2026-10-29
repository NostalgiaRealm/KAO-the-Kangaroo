/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004016d6 thunk_FUN_0049f880
 * Signature and identifiers may be inferred. Body: 004016d6-004016da
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0049f880(undefined4 *param_1,undefined2 param_2)

{
  float *pfVar1;
  int iVar2;
  DWORD DVar3;
  uint uVar4;
  float fVar5;
  int *piVar6;
  float *pfVar7;
  bool bVar8;
  float10 fVar9;
  
  if (DAT_005e3564 == 0) {
    _DAT_005e7d20 = *param_1;
    _DAT_005e7d24 = param_1[1];
    _DAT_005e7d28 = param_1[2];
    DAT_005e7d18 = param_2;
    thunk_FUN_0049dd90();
    piVar6 = &DAT_005e7d70;
    do {
      if ((piVar6[-0xe] != 0) &&
         ((((*piVar6 != -1 && ((&DAT_005ccf9c)[*piVar6 * 9] == 0)) &&
           ((&DAT_005cd41c)[piVar6[1] * 0x16] == 0)) ||
          ((iVar2 = thunk_FUN_0049f540(piVar6 + -0xe), iVar2 == 0 &&
           ((&DAT_005cd41c)[piVar6[1] * 0x16] == 0)))))) {
        piVar6[-0xe] = 0;
        *piVar6 = -1;
        if ((undefined4 *)piVar6[2] != (undefined4 *)0x0) {
          *(undefined4 *)piVar6[2] = 0;
        }
      }
      piVar6 = piVar6 + 0x15;
    } while ((int)piVar6 < 0x5edfe0);
    DVar3 = timeGetTime();
    uVar4 = (DVar3 - DAT_005e7d2c) - DAT_005edfa8;
    DVar3 = timeGetTime();
    pfVar7 = (float *)&DAT_005e7d7c;
    DAT_005e7d2c = DVar3 - DAT_005edfa8;
    do {
      pfVar1 = pfVar7 + -0x11;
      iVar2 = (&DAT_005cd41c)[(int)pfVar7[-2] * 0x16];
      if ((*pfVar1 != 0.0) &&
         ((fVar5 = pfVar7[-3], fVar5 == -NAN || ((&DAT_005ccfb8)[(int)fVar5 * 9] == 0)))) {
        if ((DAT_005edfb0 != 0) && (fVar5 == -NAN)) {
          thunk_FUN_0040b1d0(1,s_When_se_pause_sound__s_is_update_004df5c4,
                             &DAT_005cd424 + (int)pfVar7[-2] * 0x58);
        }
        if (((((uint)pfVar7[-5] & 8) != 0) && (0.0 < *pfVar7)) &&
           (fVar9 = (float10)*pfVar7 - (float10)uVar4 * (float10)0.001, *pfVar7 = (float)fVar9,
           fVar9 < (float10)0.0)) {
          *pfVar7 = 0.0;
        }
        if (((((uint)pfVar7[-5] & 8) == 0) && (*pfVar7 < 1.0)) &&
           (fVar9 = (float10)uVar4 * (float10)0.001 + (float10)*pfVar7, *pfVar7 = (float)fVar9,
           (float10)1.0 < fVar9)) {
          *pfVar7 = 1.0;
        }
        if (iVar2 == 0) {
          if ((pfVar7[-3] == -NAN) && (iVar2 = thunk_FUN_0049f540(pfVar1), iVar2 != 0)) {
            fVar5 = (float)thunk_FUN_0049db40(pfVar7[-2],pfVar7 + -4,0);
            if (fVar5 == -NAN) goto LAB_0049fb9a;
            pfVar7[-3] = fVar5;
          }
          iVar2 = thunk_FUN_0049f540(pfVar1);
          if ((iVar2 == 0) || (pfVar7[-3] == -NAN)) {
            if (pfVar7[-3] != -NAN) {
              thunk_FUN_0049dcd0(pfVar7[-3]);
            }
            pfVar7[-3] = -NAN;
            *pfVar1 = 0.0;
            if ((undefined4 *)pfVar7[-1] != (undefined4 *)0x0) {
              *(undefined4 *)pfVar7[-1] = 0;
            }
          }
          else {
            fVar9 = (float10)thunk_FUN_0049f060(pfVar1,0);
            thunk_FUN_0049df90(pfVar7[-3],(float)(fVar9 * (float10)pfVar7[2]));
            fVar9 = (float10)thunk_FUN_0049f370(pfVar1);
            thunk_FUN_0049e060(pfVar7[-3],(float)fVar9);
            thunk_FUN_0049de80(pfVar7[-3],pfVar7[1],0);
          }
        }
        else {
          iVar2 = thunk_FUN_0049f540(pfVar1);
          fVar5 = pfVar7[-3];
          if (iVar2 == 0) {
            if ((fVar5 != -NAN) && ((&DAT_005ccfb8)[(int)fVar5 * 9] == 0)) {
              thunk_FUN_0049dcd0(fVar5);
              pfVar7[-3] = -NAN;
            }
          }
          else {
            if (fVar5 == -NAN) {
              bVar8 = ((uint)pfVar7[-5] & 1) == 0;
              if (bVar8) {
                fVar5 = pfVar7[-2];
              }
              else {
                fVar5 = pfVar7[-2];
              }
              fVar5 = (float)thunk_FUN_0049db40(fVar5,pfVar7 + -4,!bVar8);
              if (fVar5 == -NAN) goto LAB_0049fb9a;
              pfVar7[-3] = fVar5;
            }
            fVar9 = (float10)thunk_FUN_0049f060(pfVar1,0);
            thunk_FUN_0049df90(pfVar7[-3],(float)(fVar9 * (float10)pfVar7[2]));
            thunk_FUN_0049de80(pfVar7[-3],pfVar7[1],0);
            fVar9 = (float10)thunk_FUN_0049f370(pfVar1);
            thunk_FUN_0049e060(pfVar7[-3],(float)fVar9);
          }
        }
      }
LAB_0049fb9a:
      pfVar7 = pfVar7 + 0x15;
    } while ((int)pfVar7 < 0x5edfec);
  }
  return;
}

