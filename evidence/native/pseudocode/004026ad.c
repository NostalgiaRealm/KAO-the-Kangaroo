// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004026ad

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004ab700(uint *param_1,float param_2,uint param_3,uint param_4,uint param_5,
                       uint param_6,int param_7)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  float fVar4;
  undefined4 uVar5;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  if ((((param_6 & 0x8000) == 0) || ((param_1[0xd] & 0x8000) == 0)) || (param_1[0x6e] == 0)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if ((((param_6 & 0x200) == 0) || ((param_1[0xd] & 0x200) == 0)) || (param_1[0x6d] == 0)) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  if (((param_6 & 0x400) == 0) || ((param_1[0xd] & 0x400) == 0)) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  if ((((((param_6 == 0) || (bVar1)) || (bVar2)) || (bVar3)) &&
      ((param_1[0x18] != 0 && ((DAT_004d2d48 & param_1[0xd]) != 0)))) && ((int)param_1[0x1b] < 0)) {
    fStack_c = ((float)param_1[1] + (float)param_1[4]) * _DAT_004c714c;
    fStack_8 = ((float)param_1[2] + (float)param_1[5]) * _DAT_004c714c;
    fStack_4 = ((float)param_1[3] + (float)param_1[6]) * _DAT_004c714c;
    if (param_1[100] != 0) {
      thunk_FUN_0045ac80(param_1[100],1);
    }
    fVar4 = (float)_DAT_004c7400;
    param_1[0x1b] = DAT_00557d3c;
    param_1[0x1e] = param_4;
    param_1[0x1c] = (uint)(param_2 * fVar4);
    *param_1 = *param_1 | 1;
    param_1[0x1a] = 0;
    param_1[0x1d] = param_3;
    param_1[0x1f] = param_5;
    param_1[0x43] = 1;
    param_1[0x22] = 0;
    if ((param_1[0xd] & 0x10) != 0) {
      thunk_FUN_004a8a60(&DAT_006357b0,param_1);
    }
    if (param_7 != 0) {
      thunk_FUN_004ab350(param_1);
    }
    uVar5 = DAT_0055a8b0;
    if ((param_1[0xd] & 0x80000) == 0) {
      uVar5 = DAT_0055a8ac;
    }
    thunk_FUN_0049e620(uVar5,&fStack_c,0x44000000,0x442f0000,0,0);
  }
  return;
}


