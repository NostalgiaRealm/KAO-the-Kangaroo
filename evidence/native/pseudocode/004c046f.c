// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004c046f

int FUN_004c046f(uint param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined1 local_1004 [4060];
  undefined4 uStackY_28;
  uint uStackY_24;
  uint uStackY_20;
  
  FUN_004b3b20();
  iVar2 = 0;
  if ((param_1 < DAT_006495dc) &&
     ((*(byte *)((&DAT_006494a0)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 8) & 1) != 0)) {
    iVar1 = FUN_004b9a00();
    if ((iVar1 != -1) && (iVar1 = FUN_004b9a00(), iVar1 != -1)) {
      param_2 = param_2 - iVar1;
      if (param_2 < 1) {
        if (param_2 < 0) {
          uStackY_20 = 0x4c055e;
          FUN_004b9a00();
          uStackY_20 = param_1;
          uStackY_24 = 0x4c0564;
          FUN_004be4a1();
          iVar2 = CallDLL();
          iVar2 = (iVar2 != 0) - 1;
          if (iVar2 == -1) {
            DAT_00647bbc = 0xd;
            DAT_00647bc0 = CallDLL();
          }
        }
      }
      else {
        uStackY_20 = 0x4c04f4;
        _memset(local_1004,0,0x1000);
        uStackY_20 = 0x8000;
        uStackY_24 = param_1;
        uStackY_28 = 0x4c04ff;
        FUN_004c0d75();
        do {
          uStackY_20 = 0x4c051e;
          iVar1 = FUN_004b8e2c();
          if (iVar1 == -1) {
            if (DAT_00647bc0 == 5) {
              DAT_00647bbc = 0xd;
            }
            iVar2 = -1;
            break;
          }
          param_2 = param_2 - iVar1;
        } while (0 < param_2);
        FUN_004c0d75();
      }
      uStackY_20 = 0x4c059c;
      FUN_004b9a00();
      return iVar2;
    }
  }
  else {
    DAT_00647bbc = 9;
  }
  return -1;
}


