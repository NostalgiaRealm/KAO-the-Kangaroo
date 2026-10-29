/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00416440 FUN_00416440
 * Signature and identifiers may be inferred. Body: 00416440-00416704
 * Decompiler message: 
 */

void FUN_00416440(int param_1,int param_2,ushort *param_3,int param_4,int param_5,int param_6,
                 undefined4 param_7)

{
  ushort *puVar1;
  uint *puVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  ushort uVar6;
  uint uVar7;
  float *pfVar8;
  int iVar9;
  int iVar10;
  int *piVar11;
  int iVar12;
  float *pfVar13;
  int iVar14;
  int local_f4;
  ushort *local_f0;
  float *local_ec;
  int local_e4;
  float local_e0;
  float local_dc;
  float local_d8;
  float local_d0;
  float local_cc;
  float local_c8;
  float local_c0;
  float local_bc;
  float local_b8;
  float local_b0;
  float local_ac;
  float local_a8;
  undefined1 local_a0 [16];
  float local_90 [16];
  undefined1 local_50 [16];
  undefined1 local_40 [64];
  
  local_e4 = -1;
  param_6 = *(int *)(*(int *)(param_1 + 0x38) + 0x24 + param_5 * 0x28) + param_6;
  thunk_FUN_0042dc50(local_40,param_7);
  thunk_FUN_0042cbd0(local_40,&DAT_004cde7c,local_40);
  if (param_4 != 0) {
    local_f4 = param_4;
    local_f0 = param_3;
    local_ec = (float *)(param_2 + 8);
    do {
      uVar6 = *local_f0;
      iVar9 = 0;
      iVar14 = 0;
      for (piVar11 = *(int **)(param_1 + 0x40); iVar12 = *piVar11,
          iVar14 + iVar12 <= (int)(uint)uVar6; piVar11 = piVar11 + 0x18) {
        iVar9 = iVar9 + 1;
        iVar14 = iVar14 + iVar12;
      }
      if (iVar9 != local_e4) {
        piVar11 = *(int **)(param_1 + 0x40) + iVar9 * 0x18;
        if (*(int *)(param_1 + 0x44) == 0) {
          puVar2 = (uint *)(*(int *)(param_1 + 0x48) +
                           (*(int *)(param_1 + 0x3c) * param_6 + iVar9) * 0xc);
          thunk_FUN_00410820(local_50,puVar2);
          thunk_FUN_004980a0(local_90,local_50);
          if ((puVar2[1] & 0x2000) != 0) {
            pfVar13 = local_90;
            iVar12 = 3;
            do {
              iVar10 = 3;
              pfVar8 = pfVar13;
              do {
                *pfVar8 = -*pfVar8;
                pfVar8 = pfVar8 + 1;
                iVar10 = iVar10 + -1;
              } while (iVar10 != 0);
              pfVar13 = pfVar13 + 4;
              iVar12 = iVar12 + -1;
            } while (iVar12 != 0);
          }
          thunk_FUN_0042cef0(local_90,puVar2);
          thunk_FUN_0042cbd0(&local_e0,local_90,local_40);
          uVar7 = ((puVar2[2] >> 10 & 7) << 3 | puVar2[1] >> 10 & 7) << 3 | *puVar2 >> 10 & 7;
        }
        else {
          puVar1 = (ushort *)
                   (*(int *)(param_1 + 0x44) + (*(int *)(param_1 + 0x3c) * param_6 + iVar9) * 0x14);
          thunk_FUN_00410590(local_a0,puVar1);
          thunk_FUN_004980a0(local_90,local_a0);
          if ((*puVar1 & 0x8000) != 0) {
            pfVar13 = local_90;
            iVar12 = 3;
            do {
              iVar10 = 3;
              pfVar8 = pfVar13;
              do {
                *pfVar8 = -*pfVar8;
                pfVar8 = pfVar8 + 1;
                iVar10 = iVar10 + -1;
              } while (iVar10 != 0);
              pfVar13 = pfVar13 + 4;
              iVar12 = iVar12 + -1;
            } while (iVar12 != 0);
          }
          thunk_FUN_0042cef0(local_90,puVar1 + 4);
          thunk_FUN_0042cbd0(&local_e0,local_90,local_40);
          uVar7 = *puVar1 & 0x7fff;
        }
        param_4 = uVar7 * *piVar11 * 0x10 + piVar11[0xb];
        local_e4 = iVar9;
      }
      pfVar13 = (float *)(((uint)uVar6 - iVar14) * 0x10 + param_4);
      local_f0 = local_f0 + 1;
      fVar3 = *pfVar13;
      fVar4 = pfVar13[1];
      fVar5 = pfVar13[2];
      local_ec[-2] = local_e0 * fVar3 + local_d0 * fVar4 + local_c0 * fVar5 + local_b0;
      local_ec[-1] = local_dc * fVar3 + local_cc * fVar4 + local_bc * fVar5 + local_ac;
      *local_ec = local_d8 * fVar3 + local_c8 * fVar4 + local_b8 * fVar5 + local_a8;
      local_f4 = local_f4 + -1;
      local_ec = local_ec + 3;
    } while (local_f4 != 0);
  }
  return;
}

