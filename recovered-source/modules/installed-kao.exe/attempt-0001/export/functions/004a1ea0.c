/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a1ea0 FUN_004a1ea0
 * Signature and identifiers may be inferred. Body: 004a1ea0-004a1f70
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004a1ea0(int param_1,undefined4 param_2,uint param_3)

{
  char cVar1;
  undefined1 uVar2;
  float fVar3;
  float *pfVar4;
  float *pfVar5;
  uint uVar6;
  float local_100 [6];
  char local_e8 [232];
  
  if (2 < param_3) {
    if (param_3 != 0) {
      pfVar5 = (float *)(param_1 + 0x1c);
      uVar6 = param_3;
      pfVar4 = (float *)&stack0xfffffef4;
      do {
        fVar3 = pfVar5[-4];
        pfVar4[7] = pfVar5[-1] * 0.00390625;
        pfVar4[8] = *pfVar5 * 0.00390625;
        pfVar4[3] = fVar3;
        pfVar4[4] = pfVar5[-3];
        cVar1 = *(char *)((int)pfVar5 + -5);
        if (cVar1 == -2) {
          pfVar4[5] = pfVar5[-5];
        }
        else {
          pfVar4[5] = _DAT_0055acf0 * pfVar5[-5];
        }
        uVar2 = *(undefined1 *)(pfVar5 + -2);
        uVar6 = uVar6 - 1;
        pfVar4[6] = 1.0 / pfVar4[5];
        *(undefined1 *)((int)pfVar4 + 0x26) = uVar2;
        *(undefined1 *)((int)pfVar4 + 0x25) = *(undefined1 *)((int)pfVar5 + -7);
        *(undefined1 *)(pfVar4 + 9) = *(undefined1 *)((int)pfVar5 + -6);
        *(char *)((int)pfVar4 + 0x27) = cVar1;
        *(undefined4 *)((int)local_100 + (-0x20 - param_1) + (int)(pfVar5 + 8)) = 0;
        pfVar5 = pfVar5 + 8;
        pfVar4 = pfVar4 + 8;
      } while (uVar6 != 0);
    }
    (*DAT_005ccda8)();
    thunk_FUN_00439550(local_100,param_3);
  }
  return;
}

