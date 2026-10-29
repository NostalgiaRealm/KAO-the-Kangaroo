// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004023a6

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0040cca0(undefined4 param_1,ushort param_2)

{
  float fVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  float10 fVar5;
  
  iVar3 = 0;
  if (DAT_00513c30 < 1) {
    return;
  }
  piVar4 = &DAT_00513e50;
  do {
    iVar2 = *piVar4;
    if ((iVar2 != 0) || ((*(byte *)(piVar4 + -0x6c) < 5 && (piVar4[-0x3b] != 1)))) {
      fVar5 = (float10)fpatan((float10)(float)piVar4[-0x82] - (float10)DAT_00578d24,
                              (float10)(float)piVar4[-0x80] - (float10)DAT_00578d2c);
      fVar1 = (float)(fVar5 * (float10)_DAT_004c70b0 -
                     (float10)param_2 * (float10)_DAT_004c7340 * (float10)_DAT_004c7098);
      if (iVar2 == 1) {
        if (DAT_005238ac != 0) {
          return;
        }
        thunk_FUN_0041c1b0(&DAT_00513c40 + iVar3 * 0xb8,fVar1);
        return;
      }
      if (iVar2 == 4) {
        if (DAT_005238ac == 0) {
          thunk_FUN_0041d240(&DAT_00513c40 + iVar3 * 0xb8,fVar1);
          return;
        }
        return;
      }
      if (iVar2 == 6) {
        if (DAT_005238ac == 0) {
          thunk_FUN_0041e690(&DAT_00513c40 + iVar3 * 0xb8,fVar1);
          return;
        }
        return;
      }
      if (iVar2 == 3) {
        if (DAT_005238ac == 0) {
          thunk_FUN_004203c0(&DAT_00513c40 + iVar3 * 0xb8,fVar1);
          return;
        }
        return;
      }
      if (iVar2 == 7) {
        if (DAT_005238ac == 0) {
          thunk_FUN_00420500(&DAT_00513c40 + iVar3 * 0xb8,fVar1);
          return;
        }
        return;
      }
      if ((*(byte *)(piVar4 + -0x34) & 1) != 0) {
        iVar2 = thunk_FUN_00407b50(piVar4 + -0x84,0x42a00000);
        if (((iVar2 != 0) && (piVar4[-10] != 0)) &&
           ((((float)_DAT_004c7330 < fVar1 && (fVar1 < (float)_DAT_004c7320)) ||
            (iVar2 = thunk_FUN_00407b50(piVar4 + -0x84,0x41400000), iVar2 != 0)))) {
          (&DAT_00513ca0)[iVar3 * 0x2e0] = 5;
          thunk_FUN_00409560(4,&DAT_00513c40 + iVar3 * 0xb8);
          thunk_FUN_00409560(7,&DAT_00513c40 + iVar3 * 0xb8);
          return;
        }
      }
    }
    iVar3 = iVar3 + 1;
    piVar4 = piVar4 + 0xb8;
    if (DAT_00513c30 <= iVar3) {
      return;
    }
  } while( true );
}


