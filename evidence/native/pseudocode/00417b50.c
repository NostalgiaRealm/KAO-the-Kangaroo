// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00417b50

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4
FUN_00417b50(undefined4 param_1,float *param_2,float *param_3,undefined4 param_4,int param_5)

{
  float fVar1;
  uint uVar2;
  float *pfVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  int local_200 [32];
  undefined1 local_180 [8];
  uint auStack_178 [30];
  float local_100 [16];
  int local_c0 [48];
  
  iVar5 = 4;
  pfVar3 = local_100 + 1;
  uVar4 = 0x1800;
  do {
    uVar2 = (uVar4 & 0xffff) >> 3;
    iVar5 = iVar5 + -1;
    pfVar3[-1] = (float)(&DAT_00628c7c)[uVar2] * (float)_DAT_004c73e0 + *param_2;
    fVar1 = (float)(&DAT_0062ac7c)[uVar2];
    *pfVar3 = -345.0;
    pfVar3[1] = fVar1 * (float)_DAT_004c73d0 + param_2[2];
    pfVar3 = pfVar3 + 4;
    uVar4 = uVar4 + 0x4000;
  } while (iVar5 != 0);
  iVar5 = 4;
  pfVar3 = local_100 + 2;
  do {
    iVar5 = iVar5 + -1;
    fVar1 = (pfVar3[-2] * *param_3 + *pfVar3 * param_3[2] + param_3[1] * pfVar3[-1] + param_3[3]) -
            (float)_DAT_004c7070;
    pfVar3[-2] = pfVar3[-2] - *param_3 * fVar1;
    pfVar3[-1] = pfVar3[-1] - param_3[1] * fVar1;
    *pfVar3 = *pfVar3 - param_3[2] * fVar1;
    pfVar3 = pfVar3 + 4;
  } while (iVar5 != 0);
  thunk_FUN_00494f00(local_180,local_100,&DAT_0057d728,4);
  if ((auStack_178[4] & auStack_178[0x1c] & auStack_178[0x14] & auStack_178[0xc]) == 0) {
    iVar5 = 0;
    do {
      *(undefined4 *)((int)local_200 + iVar5) = *(undefined4 *)((int)auStack_178 + iVar5 + 8);
      *(undefined4 *)((int)local_200 + iVar5 + 4) = *(undefined4 *)((int)auStack_178 + iVar5 + 0xc);
      *(undefined4 *)((int)local_200 + iVar5 + 8) = *(undefined4 *)((int)auStack_178 + iVar5);
      *(undefined4 *)((int)local_200 + iVar5 + 0xc) = *(undefined4 *)((int)auStack_178 + iVar5 + 4);
      *(undefined1 **)((int)local_200 + iVar5 + 0x1c) = local_180 + iVar5;
      *(int *)((int)local_200 + iVar5 + 0x18) = param_5 << 0x18;
      iVar5 = iVar5 + 0x20;
    } while (iVar5 < 0x80);
    local_200[4] = 0;
    local_200[5] = 0;
    local_200[0xc] = 0;
    local_200[0xd] = 0x3f800000;
    local_200[0x14] = 0x3f800000;
    local_200[0x15] = 0x3f800000;
    local_200[0x1c] = 0x3f800000;
    local_200[0x1d] = 0;
    if (((auStack_178[0x1c] | auStack_178[0x14] | auStack_178[0xc] | auStack_178[4]) & 0x10) == 0) {
      uVar4 = 4;
      piVar6 = local_200;
    }
    else {
      uVar4 = thunk_FUN_00495520(local_c0,local_200,4,1);
      if (uVar4 == 0) {
        return 0;
      }
      piVar6 = local_c0;
      if (uVar4 < 3) {
        return 0;
      }
    }
    (*DAT_005ccda8)(5,2);
    (*DAT_005ccda8)(3,0);
    thunk_FUN_00439550(piVar6,uVar4);
  }
  return 0;
}


