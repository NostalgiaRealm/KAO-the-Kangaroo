/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000b2cb FUN_1000b2cb
 * Signature and identifiers may be inferred. Body: 1000b2cb-1000b436
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000b2cb(ushort *param_1,uint *param_2,int *param_3)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 local_1c [3];
  uint local_10;
  uint local_c;
  int local_8;
  
  uVar1 = param_1[5];
  local_10 = *(uint *)(param_1 + 3);
  local_c = *(uint *)(param_1 + 1);
  uVar3 = uVar1 & 0x7fff;
  iVar4 = uVar3 - 0x3fff;
  local_8 = (uint)*param_1 << 0x10;
  if (iVar4 == -0x3fff) {
    iVar4 = 0;
    iVar2 = FUN_1000b223((int *)&local_10);
    if (iVar2 != 0) {
LAB_1000b3f7:
      uVar5 = 0;
      goto LAB_1000b3f9;
    }
    FUN_1000b217(&local_10);
  }
  else {
    FUN_1000b1fc((int)local_1c,&local_10);
    iVar2 = FUN_1000b170((int)&local_10,param_3[2]);
    if (iVar2 != 0) {
      iVar4 = uVar3 - 0x3ffe;
    }
    iVar2 = param_3[1];
    if (iVar4 < iVar2 - param_3[2]) {
      FUN_1000b217(&local_10);
    }
    else {
      if (iVar2 < iVar4) {
        if (*param_3 <= iVar4) {
          FUN_1000b217(&local_10);
          local_10 = local_10 | 0x80000000;
          FUN_1000b23e(&local_10,param_3[3]);
          iVar4 = param_3[5] + *param_3;
          uVar5 = 1;
          goto LAB_1000b3f9;
        }
        local_10 = local_10 & 0x7fffffff;
        iVar4 = param_3[5] + iVar4;
        FUN_1000b23e(&local_10,param_3[3]);
        goto LAB_1000b3f7;
      }
      FUN_1000b1fc((int)&local_10,local_1c);
      FUN_1000b23e(&local_10,iVar2 - iVar4);
      FUN_1000b170((int)&local_10,param_3[2]);
      FUN_1000b23e(&local_10,param_3[3] + 1);
    }
  }
  iVar4 = 0;
  uVar5 = 2;
LAB_1000b3f9:
  local_10 = iVar4 << (0x1fU - (char)param_3[3] & 0x1f) |
             -(uint)((uVar1 & 0x8000) != 0) & 0x80000000 | local_10;
  if (param_3[4] == 0x40) {
    param_2[1] = local_10;
    *param_2 = local_c;
  }
  else if (param_3[4] == 0x20) {
    *param_2 = local_10;
  }
  return uVar5;
}

