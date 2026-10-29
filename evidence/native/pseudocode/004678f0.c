// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004678f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004678f0(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  float local_b4;
  float local_b0;
  float local_ac;
  int local_a8;
  float local_a4;
  float local_a0;
  float local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_64;
  undefined4 local_30 [12];
  
  local_a0 = DAT_00578d28;
  local_ac = _DAT_004c77e4;
  if ((DAT_00578de0 == 0) && (DAT_0052486c != 0)) {
    local_ac = _DAT_004c7120;
  }
  local_a4 = DAT_00578d24 - local_ac;
  uVar3 = 0;
  local_9c = DAT_00578d2c - local_ac;
  local_b4 = DAT_00578d24 + local_ac;
  local_b0 = DAT_00578d28 + _DAT_004c70e0;
  local_ac = DAT_00578d2c + local_ac;
  if (DAT_0063578c != 0) {
    local_a8 = 0;
    do {
      puVar4 = (undefined4 *)(local_a8 + DAT_00635790);
      if ((((*(char *)((int)puVar4 + 0x29) == '\0') || (*(char *)((int)puVar4 + 0x2a) != '\0')) ||
          ((DAT_004d2d48 & puVar4[3]) == 0)) ||
         (iVar1 = thunk_FUN_004a61d0(puVar4,&local_a4,&local_b4), iVar1 == 0)) goto LAB_00467bbd;
      iVar1 = puVar4[4];
      if (iVar1 == 8) {
        iVar1 = thunk_FUN_00499240(0xb);
        *(char *)(puVar4 + 0xb) = (char)iVar1;
        thunk_FUN_0041b080(iVar1,puVar4);
        *(undefined1 *)((int)puVar4 + 0x29) = 0;
        puVar5 = local_30;
        for (iVar2 = 0xc; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar5 = *puVar4;
          puVar4 = puVar4 + 1;
          puVar5 = puVar5 + 1;
        }
        puVar4 = local_30;
      }
      switch(iVar1) {
      case 0:
        *(undefined1 *)((int)puVar4 + 0x29) = 0;
        thunk_FUN_00443050();
        DAT_00566080 = DAT_00566080 + 1;
        goto LAB_00467b2d;
      case 1:
        if (0 < DAT_004daad0) {
          *(undefined1 *)((int)puVar4 + 0x29) = 0;
          DAT_004daad0 = DAT_004daad0 + 0x32;
          if (DAT_004daad4 < DAT_004daad0) {
            DAT_004daad0 = DAT_004daad4;
            local_64 = 0xff;
            local_98 = *puVar4;
            local_94 = puVar4[1];
            local_90 = puVar4[2];
            thunk_FUN_004764e0(0xf,&local_98,0,1);
          }
        }
        break;
      case 2:
        *(undefined1 *)((int)puVar4 + 0x29) = 0;
        DAT_0056600c = DAT_0056600c + 1;
        break;
      case 3:
        *(undefined1 *)((int)puVar4 + 0x29) = 0;
        DAT_00566b74 = DAT_00566b74 + 1;
        break;
      case 4:
        if (0 < DAT_004daad0) {
          *(undefined1 *)((int)puVar4 + 0x29) = 0;
          DAT_004daad0 = DAT_004daad0 + 0x19;
          if (DAT_004daad4 < DAT_004daad0) {
            DAT_004daad0 = DAT_004daad4;
          }
        }
        break;
      case 5:
        *(undefined1 *)((int)puVar4 + 0x29) = 0;
        DAT_004daad8 = DAT_004daad8 + 1;
        thunk_FUN_0042ebd0(s_glove___id__i_004dc598,uVar3);
        break;
      case 6:
        *(undefined1 *)((int)puVar4 + 0x29) = 0;
        thunk_FUN_00443050();
        DAT_00566080 = DAT_00566080 + 10;
LAB_00467b2d:
        iVar1 = thunk_FUN_0041aff0(DAT_00566080,puVar4);
        if (iVar1 != 0) {
          DAT_0056600c = DAT_0056600c + 1;
        }
        break;
      case 7:
        *(undefined1 *)((int)puVar4 + 0x29) = 0;
        thunk_FUN_0040efe0();
        break;
      case 8:
        thunk_FUN_00463690(0,0x14,0);
        *(undefined1 *)((int)puVar4 + 0x29) = 0;
        break;
      case 9:
        *(undefined1 *)((int)puVar4 + 0x29) = 0;
        DAT_00565ab0 = DAT_00565ab0 + DAT_00566a00;
        break;
      case 10:
        *(undefined1 *)((int)puVar4 + 0x29) = 0;
        DAT_00565ab0 = DAT_00565ab0 + DAT_00566000;
      }
      if (*(char *)((int)puVar4 + 0x29) == '\0') {
        local_64 = puVar4[4];
        local_98 = *puVar4;
        local_94 = puVar4[1];
        local_90 = puVar4[2];
        thunk_FUN_004764e0(0xf,&local_98,0,1);
      }
LAB_00467bbd:
      uVar3 = uVar3 + 1;
      local_a8 = local_a8 + 0x30;
    } while (uVar3 < DAT_0063578c);
  }
  return;
}


