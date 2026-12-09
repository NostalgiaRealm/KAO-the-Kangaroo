/* Ghidra-generated inspection pseudocode, not original source or a buildable reconstruction. module=disc-data-input.dll sha256=62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0 */
/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10001000 interface_table_entry_10001000
 * Signature and identifiers may be inferred. Body: 10001000-100010ad
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 interface_table_entry_10001000(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  
  iVar3 = 0x500;
  iVar1 = DirectInputCreateA(DAT_1000a550,0x500,&DAT_1000a558,0);
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x3a);
    return 0;
  }
  iVar1 = FUN_10001890();
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x3e);
    return 0;
  }
  if (iVar3 == 0) {
    DAT_1000a560 = 0;
  }
  else {
    iVar1 = FUN_100017b0();
    if (iVar1 < 0) {
      FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x43);
      return 0;
    }
  }
  puVar2 = &DAT_1000a430;
  for (iVar1 = 0x45; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  DAT_1000a260 = 0;
  _DAT_1000a42c = 0;
  return 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100010b0 interface_table_entry_100010b0
 * Signature and identifiers may be inferred. Body: 100010b0-100010e7
 * Decompiler message: 
 */

int interface_table_entry_100010b0(void)

{
  if (DAT_1000a260 != 0) {
    FUN_10002f28((uint *)s__NumJoys_10009098,(uint *)s_C__xl_input_input_cpp_10009080,0x53);
  }
  (**(code **)(*DAT_1000a558 + 0x10))(DAT_1000a558,4,enumeration_callback_100016b0,DAT_1000a558,1);
  return DAT_1000a260;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100010f0 FUN_100010f0
 * Signature and identifiers may be inferred. Body: 100010f0-10001124
 * Decompiler message: 
 */

void FUN_100010f0(void)

{
  DAT_1000a428._0_1_ = 1;
  if (DAT_1000a564 != (int *)0x0) {
    (**(code **)(*DAT_1000a564 + 0x1c))(DAT_1000a564);
  }
  if (DAT_1000a55c != (int *)0x0) {
    (**(code **)(*DAT_1000a55c + 0x1c))(DAT_1000a55c);
  }
  if (DAT_1000a560 != (int *)0x0) {
    (**(code **)(*DAT_1000a560 + 0x1c))(DAT_1000a560);
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10001130 interface_table_entry_10001130
 * Signature and identifiers may be inferred. Body: 10001130-10001164
 * Decompiler message: 
 */

void interface_table_entry_10001130(void)

{
  DAT_1000a428._0_1_ = 0;
  if (DAT_1000a564 != (int *)0x0) {
    (**(code **)(*DAT_1000a564 + 0x20))(DAT_1000a564);
  }
  if (DAT_1000a55c != (int *)0x0) {
    (**(code **)(*DAT_1000a55c + 0x20))(DAT_1000a55c);
  }
  if (DAT_1000a560 != (int *)0x0) {
    (**(code **)(*DAT_1000a560 + 0x20))(DAT_1000a560);
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10001170 interface_table_entry_10001170
 * Signature and identifiers may be inferred. Body: 10001170-100011e9
 * Decompiler message: 
 */

void interface_table_entry_10001170(void)

{
  if (DAT_1000a55c != (int *)0x0) {
    (**(code **)(*DAT_1000a55c + 0x20))(DAT_1000a55c);
    (**(code **)(*DAT_1000a55c + 8))(DAT_1000a55c);
    DAT_1000a55c = (int *)0x0;
  }
  if (DAT_1000a560 != (int *)0x0) {
    (**(code **)(*DAT_1000a560 + 0x20))(DAT_1000a560);
    (**(code **)(*DAT_1000a560 + 8))(DAT_1000a560);
    DAT_1000a560 = (int *)0x0;
  }
  if (DAT_1000a564 != (int *)0x0) {
    (**(code **)(*DAT_1000a564 + 0x20))(DAT_1000a564);
    (**(code **)(*DAT_1000a564 + 8))(DAT_1000a564);
    DAT_1000a564 = (int *)0x0;
  }
  if (DAT_1000a558 != (int *)0x0) {
    (**(code **)(*DAT_1000a558 + 8))(DAT_1000a558);
    DAT_1000a558 = (int *)0x0;
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100011f0 interface_table_entry_100011f0
 * Signature and identifiers may be inferred. Body: 100011f0-10001278
 * Decompiler message: 
 */

void interface_table_entry_100011f0(int param_1)

{
  int iVar1;
  
  if (DAT_1000a260 <= param_1) {
    FUN_10002f28((uint *)s_devicenum_<_NumJoys_100090bc,(uint *)s_C__xl_input_input_cpp_10009080,
                 0x91);
  }
  if (DAT_1000a564 != (int *)0x0) {
    (**(code **)(*DAT_1000a564 + 0x20))(DAT_1000a564);
    (**(code **)(*DAT_1000a564 + 8))(DAT_1000a564);
    DAT_1000a564 = (int *)0x0;
  }
  iVar1 = FUN_10001530();
  if (iVar1 == 0) {
    OutputDebugStringA(s_Joy_creation_error___100090a4);
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10001280 interface_table_entry_10001280
 * Signature and identifiers may be inferred. Body: 10001280-100012e7
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void interface_table_entry_10001280(void)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  undefined4 *puVar4;
  char acStack_114 [276];
  
  pcVar3 = acStack_114;
  for (iVar2 = 0x45; iVar2 != 0; iVar2 = iVar2 + -1) {
    pcVar3[0] = '\0';
    pcVar3[1] = '\0';
    pcVar3[2] = '\0';
    pcVar3[3] = '\0';
    pcVar3 = pcVar3 + 4;
  }
  FUN_100012f0(acStack_114);
  FUN_100013e0();
  iVar2 = 0;
  do {
    if ((*(char *)((int)&DAT_1000a430 + iVar2) == '\0') &&
       (iVar1 = iVar2, acStack_114[iVar2] != '\0')) break;
    iVar2 = iVar2 + 1;
    iVar1 = _DAT_1000a42c;
  } while (iVar2 < 0x114);
  _DAT_1000a42c = iVar1;
  pcVar3 = acStack_114;
  puVar4 = &DAT_1000a430;
  for (iVar2 = 0x45; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *(undefined4 *)pcVar3;
    pcVar3 = pcVar3 + 4;
    puVar4 = puVar4 + 1;
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100012f0 FUN_100012f0
 * Signature and identifiers may be inferred. Body: 100012f0-100013d7
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100012f0(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  uint uVar3;
  undefined1 *puVar4;
  char *pcVar5;
  undefined1 auStack_400 [1024];
  
  if ((DAT_1000a55c != (int *)0x0) && ((char)DAT_1000a428 != '\0')) {
    do {
      iVar1 = (**(code **)(*DAT_1000a55c + 0x24))(DAT_1000a55c,0x100,param_1);
      if (iVar1 != -0x7ff8ffe2) break;
      iVar1 = (**(code **)(*DAT_1000a55c + 0x1c))(DAT_1000a55c);
      if (iVar1 < 0) {
        pcVar2 = FUN_100019a0(iVar1);
        uVar3 = DAT_1000a428 & 0xff;
        puVar4 = auStack_400;
        pcVar5 = s_bActive__i___DInput_keyboard_upd_100090d0;
        FUN_10003212(puVar4,(byte *)s_bActive__i___DInput_keyboard_upd_100090d0);
        (*DAT_1000a568)(auStack_400,puVar4,pcVar5,uVar3,iVar1,pcVar2);
        return 0;
      }
    } while (iVar1 == -0x7ff8ffe2);
    if (iVar1 < 0) {
      pcVar2 = FUN_100019a0(iVar1);
      uVar3 = DAT_1000a428 & 0xff;
      puVar4 = auStack_400;
      pcVar5 = s_bActive__i___DInput_keyboard_upd_10009118;
      FUN_10003212(puVar4,(byte *)s_bActive__i___DInput_keyboard_upd_10009118);
      (*DAT_1000a568)(auStack_400,puVar4,pcVar5,uVar3,iVar1,pcVar2);
      return 0;
    }
  }
  return 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100013e0 FUN_100013e0
 * Signature and identifiers may be inferred. Body: 100013e0-1000149c
 * Decompiler message: 
 */

undefined4 FUN_100013e0(void)

{
  int iVar1;
  bool bVar2;
  int *piVar3;
  int iVar4;
  int *apiStack_54 [9];
  byte abStack_30 [36];
  int iStack_c;
  
  if (DAT_1000a564 == (int *)0x0) {
    return 1;
  }
  apiStack_54[0] = DAT_1000a564;
  iVar1 = (**(code **)(*DAT_1000a564 + 100))();
  if (iVar1 != 0) {
    return 0;
  }
  iVar4 = 0x50;
  piVar3 = DAT_1000a564;
  iVar1 = (**(code **)(*DAT_1000a564 + 0x24))(DAT_1000a564,0x50,apiStack_54);
  if (iVar1 != 0) {
    if (iVar1 == -0x7ff8ffe2) {
      FUN_100010f0();
    }
    return 0;
  }
  DAT_1000a544 = piVar3;
  DAT_1000a548 = iVar4;
  if ((int)piVar3 < 0) {
    *(undefined1 *)(iStack_c + 0xfe) = 0x80;
  }
  if (0 < (int)DAT_1000a544) {
    *(undefined1 *)(iStack_c + 0xff) = 0x80;
  }
  bVar2 = false;
  if (DAT_1000a548 < 0) {
    *(undefined1 *)(iStack_c + 0xfc) = 0x80;
    bVar2 = DAT_1000a548 < 0;
  }
  if (DAT_1000a548 != 0 && !bVar2) {
    *(undefined1 *)(iStack_c + 0xfd) = 0x80;
  }
  iVar1 = 0;
  do {
    if ((abStack_30[iVar1] & 0x80) != 0) {
      *(undefined1 *)(iVar1 + 0x104 + iStack_c) = 1;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x10);
  return 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100014a0 FUN_100014a0
 * Signature and identifiers may be inferred. Body: 100014a0-100014e7
 * Decompiler message: 
 */

void __cdecl FUN_100014a0(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  local_10 = param_2;
  local_4 = param_4;
  local_8 = param_3;
  local_18 = 0x18;
  local_14 = 0x10;
  local_c = 1;
  (**(code **)(*param_1 + 0x18))(param_1,4,&local_18);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100014f0 FUN_100014f0
 * Signature and identifiers may be inferred. Body: 100014f0-1000152f
 * Decompiler message: 
 */

void __cdecl FUN_100014f0(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  local_c = param_2;
  local_4 = param_3;
  local_14 = 0x14;
  local_10 = 0x10;
  local_8 = 1;
  (**(code **)(*param_1 + 0x18))(param_1,5,&local_14);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10001530 FUN_10001530
 * Signature and identifiers may be inferred. Body: 10001530-100016ae
 * Decompiler message: 
 */

undefined4 FUN_10001530(void)

{
  int iVar1;
  int *piVar2;
  char *lpOutputString;
  undefined1 *puVar3;
  undefined1 local_4 [4];
  
  if (DAT_1000a558 == (int *)0x0) {
    FUN_10002f28((uint *)&DAT_10009300,(uint *)s_C__xl_input_input_cpp_10009080,0x14b);
  }
  puVar3 = &stack0x00000004;
  piVar2 = DAT_1000a558;
  iVar1 = (**(code **)(*DAT_1000a558 + 0xc))(DAT_1000a558,puVar3,local_4,0);
  if (iVar1 != 0) {
    OutputDebugStringA(s_IDirectInput__CreateDevice_FAILE_100092dc);
    return 0;
  }
  iVar1 = (**(code **)(*piVar2 + 0x2c))(piVar2,DWORD_ARRAY_10001e60);
  if (iVar1 != 0) {
    OutputDebugStringA(s_IDirectInputDevice__SetDataForma_100092b0);
    (**(code **)(*piVar2 + 8))(piVar2);
    return 0;
  }
  iVar1 = (**(code **)(*piVar2 + 0x34))(piVar2,DAT_1000a264,6);
  if (iVar1 == 0) {
    iVar1 = FUN_100014a0(piVar2,0,0xfffffc18,1000);
    if (iVar1 < 0) {
      lpOutputString = s_IDirectInputDevice_DIPH_RANGE_fo_1000924c;
    }
    else {
      iVar1 = FUN_100014a0(piVar2,4,0xfffffc18,1000);
      if (iVar1 < 0) {
        lpOutputString = s_IDirectInputDevice_DIPH_RANGE_fo_10009218;
      }
      else {
        iVar1 = FUN_100014f0(piVar2,0,5000);
        if (iVar1 < 0) {
          lpOutputString = s_IDirectInputDevice___SetProperty_100091dc;
        }
        else {
          iVar1 = FUN_100014f0(piVar2,4,5000);
          if (-1 < iVar1) {
            if (puVar3 == (undefined1 *)0x0) {
              (**(code **)(*piVar2 + 8))(piVar2);
              return 1;
            }
            (**(code **)*piVar2)(piVar2,&DAT_10008160,&DAT_1000a564);
            piVar2 = DAT_1000a564;
            (**(code **)(*DAT_1000a564 + 0x1c))();
            OutputDebugStringA(s_Current_device_fulfills_all_requ_10009160);
            (**(code **)(*piVar2 + 8))(piVar2);
            return 1;
          }
          lpOutputString = s_IDirectInputDevice___SetProperty_100091a0;
        }
      }
    }
  }
  else {
    lpOutputString = s_IDirectInputDevice__SetCooperati_10009280;
  }
  OutputDebugStringA(lpOutputString);
  (**(code **)(*piVar2 + 8))(piVar2);
  return 0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100016b0 enumeration_callback_100016b0
 * Signature and identifiers may be inferred. Body: 100016b0-100017ae
 * Decompiler message: 
 */

undefined4 enumeration_callback_100016b0(int param_1)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  CHAR aCStack_800 [1024];
  CHAR aCStack_400 [1024];
  
  OutputDebugStringA(aCStack_800);
  iVar2 = FUN_10001530();
  if ((iVar2 != 0) && (DAT_1000a260 < 0x10)) {
    uVar4 = 0xffffffff;
    pcVar3 = (char *)(param_1 + 300);
    do {
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    pcVar3 = _malloc(~uVar4 - 1);
    uVar4 = 0xffffffff;
    *(char **)(&DAT_1000a268 + DAT_1000a260 * 0x18) = pcVar3;
    pcVar6 = (char *)(param_1 + 300);
    do {
      pcVar7 = pcVar6;
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      pcVar7 = pcVar6 + 1;
      cVar1 = *pcVar6;
      pcVar6 = pcVar7;
    } while (cVar1 != '\0');
    uVar4 = ~uVar4;
    pcVar6 = pcVar7 + -uVar4;
    for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
      *(undefined4 *)pcVar3 = *(undefined4 *)pcVar6;
      pcVar6 = pcVar6 + 4;
      pcVar3 = pcVar3 + 4;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *pcVar3 = *pcVar6;
      pcVar6 = pcVar6 + 1;
      pcVar3 = pcVar3 + 1;
    }
    iVar2 = DAT_1000a260 * 0x18;
    *(undefined4 *)(&DAT_1000a26c + iVar2) = 4;
    *(undefined4 *)(&DAT_1000a270 + iVar2) = *(undefined4 *)(param_1 + 4);
    *(undefined4 *)(&DAT_1000a274 + iVar2) = *(undefined4 *)(param_1 + 8);
    *(undefined4 *)(&DAT_1000a278 + iVar2) = *(undefined4 *)(param_1 + 0xc);
    *(undefined4 *)(&DAT_1000a27c + iVar2) = *(undefined4 *)(param_1 + 0x10);
    OutputDebugStringA(aCStack_400);
    DAT_1000a260 = DAT_1000a260 + 1;
  }
  return 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100017b0 FUN_100017b0
 * Signature and identifiers may be inferred. Body: 100017b0-10001889
 * Decompiler message: 
 */

int FUN_100017b0(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(*DAT_1000a558 + 0xc))(DAT_1000a558,&DAT_10008240,&DAT_1000a560,0);
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x19e);
    return iVar1;
  }
  iVar1 = (**(code **)(*DAT_1000a560 + 0x2c))(DAT_1000a560,DWORD_ARRAY_10001ef0);
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x1a1);
    return iVar1;
  }
  iVar1 = (**(code **)(*DAT_1000a560 + 0x34))(DAT_1000a560,DAT_1000a264,5);
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x1a4);
    return iVar1;
  }
  iVar1 = (**(code **)(*DAT_1000a560 + 0x1c))(DAT_1000a560);
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x1a7);
    return iVar1;
  }
  OutputDebugStringA(s_Mouse_init_done_succesfull_10009304);
  return 0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10001890 FUN_10001890
 * Signature and identifiers may be inferred. Body: 10001890-1000199a
 * Decompiler message: 
 */

int FUN_10001890(void)

{
  int iVar1;
  char *pcVar2;
  undefined1 *puVar3;
  char *pcVar4;
  
  iVar1 = (**(code **)(*DAT_1000a558 + 0xc))();
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x1b2);
    return iVar1;
  }
  iVar1 = (**(code **)(*DAT_1000a55c + 0x2c))();
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x1b5);
    return iVar1;
  }
  iVar1 = (**(code **)(*DAT_1000a55c + 0x34))();
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x1b8);
    return iVar1;
  }
  iVar1 = (**(code **)(*DAT_1000a55c + 0x1c))(DAT_1000a55c);
  if (iVar1 < 0) {
    pcVar2 = FUN_100019a0(iVar1);
    puVar3 = &stack0xfffffbd8;
    pcVar4 = s_Acquire___s_10009340;
    FUN_10003212(puVar3,(byte *)s_Acquire___s_10009340);
    (*DAT_1000a568)(&stack0xfffffbd8,puVar3,pcVar4,pcVar2);
    return iVar1;
  }
  OutputDebugStringA(s_Keyboard_init_done_succesfull_10009320);
  return 0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100019a0 FUN_100019a0
 * Signature and identifiers may be inferred. Body: 100019a0-10001b04
 * Decompiler message: 
 */

char * __cdecl FUN_100019a0(int param_1)

{
  if (param_1 < -0x7ffbfdf7) {
    if (param_1 == -0x7ffbfdf8) {
      return s_DIERR_EFFECTPLAYING_10009470;
    }
    if (param_1 < -0x7ffbfdfe) {
      if (param_1 == -0x7ffbfdff) {
        return s_DIERR_DEVICEFULL_10009504;
      }
      if (param_1 < -0x7ffbfeef) {
        if (param_1 == -0x7ffbfef0) {
          return s_DIERR_NOAGGREGATION_10009544;
        }
        if (param_1 == -0x7fffbfff) {
          return s_DIERR_UNSUPPORTED_10009558;
        }
        if (param_1 == -0x7fffbffe) {
          return s_DIERR_NOINTERFACE_1000956c;
        }
        if (param_1 == -0x7fffbffb) {
          return s_DIERR_GENERIC_10009580;
        }
      }
      else {
        if (param_1 == -0x7ffbfeac) {
          return s_DIERR_DEVICENOTREG_10009518;
        }
        if (param_1 == -0x7ffbfe00) {
          return s_DIERR_INSUFFICIENTPRIVS_1000952c;
        }
      }
    }
    else {
      switch(param_1) {
      case -0x7ffbfdfe:
        return s_DIERR_MOREDATA_100094f4;
      case -0x7ffbfdfd:
        return s_DIERR_NOTDOWNLOADED_100094e0;
      case -0x7ffbfdfc:
        return s_DIERR_HASEFFECTS_100094cc;
      case -0x7ffbfdfb:
        return s_DIERR_NOTEXCLUSIVEACQUIRED_100094b0;
      case -0x7ffbfdfa:
        return s_DIERR_INCOMPLETEEFFECT_10009498;
      case -0x7ffbfdf9:
        return s_DIERR_NOTBUFFERED_10009484;
      }
    }
  }
  else if (param_1 < -0x7ff8ffa8) {
    if (param_1 == -0x7ff8ffa9) {
      return s_DIERR_INVALIDPARAM_100093e4;
    }
    switch(param_1) {
    case -0x7ff8fffe:
      return s_DIERR_NOTFOUND_10009460;
    case -0x7ff8fffb:
      return s_DIERR_OTHERAPPHASPRIO_1000941c;
    case -0x7ff8fff4:
      return s_DIERR_NOTACQUIRED_100093f8;
    case -0x7ff8fff2:
      return s_DIERR_OUTOFMEMORY_1000944c;
    case -0x7ff8ffeb:
      return s_DIERR_NOTINITIALIZED_10009434;
    case -0x7ff8ffe2:
      return s_DIERR_INPUTLOST_1000940c;
    }
  }
  else if (param_1 < -0x7ff8fb81) {
    if (param_1 == -0x7ff8fb82) {
      return s_DIERR_OLDDIRECTINPUTVERSION_100093a4;
    }
    if (param_1 == -0x7ff8ff89) {
      return s_DIERR_BADDRIVERVER_100093c0;
    }
    if (param_1 == -0x7ff8ff56) {
      return s_DIERR_ACQUIRED_100093d4;
    }
  }
  else {
    if (param_1 == -0x7ff8fb7f) {
      return s_DIERR_BETADIRECTINPUTVERSION_1000934c;
    }
    if (param_1 == -0x7ff8fb21) {
      return s_DIERR_ALREADYINITIALIZED_1000936c;
    }
  }
  FUN_10003212(&DAT_1000a3e8,(byte *)s_Unknown_error__Code_0x_08X_10009388);
  return &DAT_1000a3e8;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10001b60 _QueryInterface@12
 * Signature and identifiers may be inferred. Body: 10001b60-10001b84
 * Decompiler message: 
 */

undefined * _QueryInterface_12(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
                    /* 0x1b60  1  _QueryInterface@12 */
  DAT_1000a568 = param_3;
  DAT_1000a264 = param_1;
  DAT_1000a550 = param_2;
  return &DAT_10009030;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10001b90 DINPUT.DLL::DirectInputCreateA
 * Signature and identifiers may be inferred. Body: 10001b90-10001b95
 * Decompiler message: 
 */

void DirectInputCreateA(void)

{
                    /* WARNING: Could not recover jumptable at 0x10001b90. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DirectInputCreateA();
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10002f28 FUN_10002f28
 * Signature and identifiers may be inferred. Body: 10002f28-10003211
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_10002f28(uint *param_1,uint *param_2,uint param_3)

{
  code *pcVar1;
  DWORD DVar2;
  size_t sVar3;
  size_t sVar4;
  int iVar5;
  uint *_Dest;
  undefined4 uStackY_358;
  uint uVar6;
  uint local_324 [65];
  uint local_220 [135];
  
  if ((DAT_1000a578 == 1) || ((DAT_1000a578 == 0 && (DAT_1000a57c == 1)))) {
    if ((_DAT_10009614 & 0x10c) == 0) {
      FUN_10003652((FILE *)&DAT_10009608,(int *)0x0,4,0);
    }
    FUN_10003616((int *)&DAT_10009608,(byte *)s_Assertion_failed___s__file__s__l_10009590);
    FUN_100034b0((int *)&DAT_10009608);
  }
  else {
    FUN_10003f00(local_220,(uint *)"Assertion failed!");
    FUN_10003f10(local_220,(uint *)PTR_DAT_100095c0);
    FUN_10003f10(local_220,(uint *)"Program: ");
    DVar2 = GetModuleFileNameA((HMODULE)0x0,(LPSTR)local_324,0x104);
    if (DVar2 == 0) {
      FUN_10003f00(local_324,(uint *)"<program name unknown>");
    }
    _Dest = local_324;
    sVar3 = _strlen((char *)local_324);
    if (0x3c < sVar3 + 0xb) {
      sVar3 = _strlen((char *)local_324);
      _Dest = (uint *)((int)&uStackY_358 + sVar3 + 3);
      _strncpy((char *)_Dest,PTR_DAT_100095b8,3);
    }
    FUN_10003f10(local_220,_Dest);
    FUN_10003f10(local_220,(uint *)PTR_DAT_100095bc);
    FUN_10003f10(local_220,(uint *)"File: ");
    sVar3 = _strlen((char *)param_2);
    if (sVar3 + 8 < 0x3d) {
      FUN_10003f10(local_220,param_2);
    }
    else {
      _strncat((char *)local_220,(char *)param_2,0x31);
      FUN_10003f10(local_220,(uint *)PTR_DAT_100095b8);
    }
    FUN_10003f10(local_220,(uint *)PTR_DAT_100095bc);
    FUN_10003f10(local_220,(uint *)"Line: ");
    uVar6 = 10;
    sVar3 = _strlen((char *)local_220);
    FUN_10003bc7(param_3,(char *)((int)local_220 + sVar3),uVar6);
    FUN_10003f10(local_220,(uint *)PTR_DAT_100095c0);
    FUN_10003f10(local_220,(uint *)"Expression: ");
    sVar3 = _strlen((char *)param_1);
    sVar4 = _strlen((char *)local_220);
    if (sVar3 + 0xb0 + sVar4 < 0x21d) {
      FUN_10003f10(local_220,param_1);
    }
    else {
      sVar3 = _strlen((char *)local_220);
      _strncat((char *)local_220,(char *)param_1,0x169 - sVar3);
      FUN_10003f10(local_220,(uint *)PTR_DAT_100095b8);
    }
    FUN_10003f10(local_220,(uint *)PTR_DAT_100095c0);
    FUN_10003f10(local_220,
                 (uint *)
                 "For information on how your program can cause an assertion\nfailure, see the Visual C++ documentation on asserts"
                );
    FUN_10003f10(local_220,(uint *)PTR_DAT_100095c0);
    FUN_10003f10(local_220,(uint *)"(Press Retry to debug the application - JIT must be enabled)");
    uStackY_358 = 0x100031aa;
    iVar5 = FUN_10003b3e(local_220,"Microsoft Visual C++ Runtime Library",0x12012);
    if (iVar5 == 3) {
      FUN_1000397f((DWORD *)0x16);
                    /* WARNING: Subroutine does not return */
      __exit(3);
    }
    if (iVar5 == 4) {
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
    if (iVar5 == 5) {
      return;
    }
  }
  FUN_10003499();
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003212 FUN_10003212
 * Signature and identifiers may be inferred. Body: 10003212-10003263
 * Decompiler message: 
 */

int __cdecl FUN_10003212(undefined1 *param_1,byte *param_2)

{
  int iVar1;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_1c = param_1;
  local_24 = param_1;
  local_18 = 0x42;
  local_20 = 0x7fffffff;
  iVar1 = FUN_10004108((int *)&local_24,param_2,(undefined4 *)&stack0x0000000c);
  local_20 = local_20 + -1;
  if (local_20 < 0) {
    FUN_10003ff0(0,(int *)&local_24);
  }
  else {
    *local_24 = 0;
  }
  return iVar1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003264 _malloc
 * Signature and identifiers may be inferred. Body: 10003264-10003275
 * Decompiler message: 
 */

/* Library Function - Single Match
    _malloc
   
   Library: Visual Studio 2003 Release */

void * __cdecl _malloc(size_t _Size)

{
  void *pvVar1;
  
  pvVar1 = __nh_malloc(_Size,DAT_1000a5e8);
  return pvVar1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003276 __nh_malloc
 * Signature and identifiers may be inferred. Body: 10003276-100032a1
 * Decompiler message: 
 */

/* Library Function - Single Match
    __nh_malloc
   
   Library: Visual Studio 2003 Release */

void * __cdecl __nh_malloc(size_t _Size,int _NhFlag)

{
  int *piVar1;
  int iVar2;
  
  if (_Size < 0xffffffe1) {
    do {
      piVar1 = FUN_100032a2((uint *)_Size);
      if (piVar1 != (int *)0x0) {
        return piVar1;
      }
      if (_NhFlag == 0) {
        return (void *)0x0;
      }
      iVar2 = FUN_10004912(_Size);
    } while (iVar2 != 0);
  }
  return (void *)0x0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100032a2 FUN_100032a2
 * Signature and identifiers may be inferred. Body: 100032a2-100032ef
 * Decompiler message: 
 */

int * __cdecl FUN_100032a2(uint *param_1)

{
  int *piVar1;
  
  if (param_1 <= DAT_1000991c) {
    FUN_10004a73(9);
    piVar1 = FUN_10004e7d(param_1);
    FUN_10004ad4(9);
    if (piVar1 != (int *)0x0) {
      return piVar1;
    }
  }
  if (param_1 == (uint *)0x0) {
    param_1 = (uint *)0x1;
  }
  piVar1 = HeapAlloc(DAT_1000ac3c,0,(int)param_1 + 0xfU & 0xfffffff0);
  return piVar1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100032f0 FUN_100032f0
 * Signature and identifiers may be inferred. Body: 100032f0-100033c8
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_100032f0(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_2 == 1) {
    DAT_1000a588 = GetVersion();
    iVar1 = FUN_1000492d(1);
    if (iVar1 != 0) {
      _DAT_1000a594 = DAT_1000a588 >> 8 & 0xff;
      _DAT_1000a590 = DAT_1000a588 & 0xff;
      DAT_1000a588 = DAT_1000a588 >> 0x10;
      _DAT_1000a58c = _DAT_1000a590 * 0x100 + _DAT_1000a594;
      iVar1 = FUN_10005332();
      if (iVar1 != 0) {
        DAT_1000bc64 = GetCommandLineA();
        DAT_1000a570 = FUN_100059d4();
        FUN_100054be();
        FUN_10005787();
        FUN_100056ce();
        FUN_10003861();
        DAT_1000a56c = DAT_1000a56c + 1;
        goto LAB_100033c3;
      }
      FUN_10004969();
    }
LAB_10003350:
    uVar2 = 0;
  }
  else {
    if (param_2 == 0) {
      if (DAT_1000a56c < 1) goto LAB_10003350;
      DAT_1000a56c = DAT_1000a56c + -1;
      if (DAT_1000a5c0 == 0) {
        FUN_1000389f();
      }
      FUN_1000567a();
      FUN_10005386();
      FUN_10004969();
    }
    else if (param_2 == 3) {
      FUN_1000541e((LPVOID)0x0);
    }
LAB_100033c3:
    uVar2 = 1;
  }
  return uVar2;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100033c9 entry
 * Signature and identifiers may be inferred. Body: 100033c9-10003465
 * Decompiler message: 
 */

int entry(undefined4 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = param_2;
  iVar2 = DAT_1000a56c;
  if (param_2 != 0) {
    if ((param_2 != 1) && (param_2 != 2)) goto LAB_10003411;
    if ((DAT_1000bc68 != (code *)0x0) &&
       (iVar2 = (*DAT_1000bc68)(param_1,param_2,param_3), iVar2 == 0)) {
      return 0;
    }
    iVar2 = FUN_100032f0(param_1,param_2);
  }
  if (iVar2 == 0) {
    return 0;
  }
LAB_10003411:
  iVar2 = FUN_10005b06();
  if (param_2 == 1) {
    if (iVar2 != 0) {
      return iVar2;
    }
    FUN_100032f0(param_1,0);
  }
  if ((param_2 != 0) && (param_2 != 3)) {
    return iVar2;
  }
  iVar3 = FUN_100032f0(param_1,param_2);
  param_2 = iVar2;
  if (iVar3 == 0) {
    param_2 = 0;
  }
  if (param_2 != 0) {
    if (DAT_1000bc68 != (code *)0x0) {
      iVar2 = (*DAT_1000bc68)(param_1,iVar1,param_3);
      return iVar2;
    }
    return param_2;
  }
  return 0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003466 __amsg_exit
 * Signature and identifiers may be inferred. Body: 10003466-10003495
 * Decompiler message: 
 */

/* Library Function - Single Match
    __amsg_exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __amsg_exit(int param_1)

{
  if ((DAT_1000a578 == 1) || ((DAT_1000a578 == 0 && (DAT_1000a57c == 1)))) {
    FUN_10005b0c();
  }
  FUN_10005b45(param_1);
  (*(code *)PTR___exit_100095c4)(0xff);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003499 FUN_10003499
 * Signature and identifiers may be inferred. Body: 10003499-100034af
 * Decompiler message: 
 */

void FUN_10003499(void)

{
  FUN_10005b45(10);
  FUN_1000397f((DWORD *)0x16);
                    /* WARNING: Subroutine does not return */
  __exit(3);
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100034b0 FUN_100034b0
 * Signature and identifiers may be inferred. Body: 100034b0-100034de
 * Decompiler message: 
 */

int __cdecl FUN_100034b0(int *param_1)

{
  int iVar1;
  
  if (param_1 == (int *)0x0) {
    iVar1 = FUN_10003572(0);
    return iVar1;
  }
  FUN_100037bd((uint)param_1);
  iVar1 = FUN_100034df(param_1);
  FUN_1000380f((uint)param_1);
  return iVar1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100034df FUN_100034df
 * Signature and identifiers may be inferred. Body: 100034df-1000350c
 * Decompiler message: 
 */

int __cdecl FUN_100034df(int *param_1)

{
  int iVar1;
  
  iVar1 = FUN_1000350d(param_1);
  if (iVar1 != 0) {
    return -1;
  }
  if ((*(byte *)((int)param_1 + 0xd) & 0x40) != 0) {
    iVar1 = FUN_10005c98(param_1[4]);
    return -(uint)(iVar1 != 0);
  }
  return 0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000350d FUN_1000350d
 * Signature and identifiers may be inferred. Body: 1000350d-10003568
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000350d(int *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar2 = 0;
  if ((((byte)param_1[3] & 3) == 2) && ((param_1[3] & 0x108U) != 0)) {
    uVar3 = *param_1 - param_1[2];
    if (0 < (int)uVar3) {
      uVar1 = FUN_10005d2b(param_1[4],(char *)param_1[2],uVar3);
      if (uVar1 == uVar3) {
        if ((param_1[3] & 0x80U) != 0) {
          param_1[3] = param_1[3] & 0xfffffffd;
        }
      }
      else {
        param_1[3] = param_1[3] | 0x20;
        uVar2 = 0xffffffff;
      }
    }
  }
  param_1[1] = 0;
  *param_1 = param_1[2];
  return uVar2;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003569 gap_routine_10003569
 * Signature and identifiers may be inferred. Body: 10003569-10003571
 * Decompiler message: 
 */

void gap_routine_10003569(void)

{
  FUN_10003572(1);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003572 FUN_10003572
 * Signature and identifiers may be inferred. Body: 10003572-10003615
 * Decompiler message: 
 */

int __cdecl FUN_10003572(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar5 = 0;
  FUN_10004a73(2);
  iVar4 = 0;
  if (0 < DAT_1000bc60) {
    do {
      iVar2 = *(int *)(DAT_1000ac54 + iVar4 * 4);
      if ((iVar2 != 0) && ((*(byte *)(iVar2 + 0xc) & 0x83) != 0)) {
        FUN_100037ec(iVar4,iVar2);
        piVar1 = *(int **)(DAT_1000ac54 + iVar4 * 4);
        if ((piVar1[3] & 0x83U) != 0) {
          if (param_1 == 1) {
            iVar2 = FUN_100034df(piVar1);
            if (iVar2 != -1) {
              iVar3 = iVar3 + 1;
            }
          }
          else if ((param_1 == 0) && ((piVar1[3] & 2U) != 0)) {
            iVar2 = FUN_100034df(piVar1);
            if (iVar2 == -1) {
              iVar5 = -1;
            }
          }
        }
        FUN_1000383e(iVar4,*(int *)(DAT_1000ac54 + iVar4 * 4));
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < DAT_1000bc60);
  }
  FUN_10004ad4(2);
  if (param_1 != 1) {
    iVar3 = iVar5;
  }
  return iVar3;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003616 FUN_10003616
 * Signature and identifiers may be inferred. Body: 10003616-10003651
 * Decompiler message: 
 */

int __cdecl FUN_10003616(int *param_1,byte *param_2)

{
  int iVar1;
  int iVar2;
  
  FUN_100037bd((uint)param_1);
  iVar1 = FUN_10005f1b(param_1);
  iVar2 = FUN_10004108(param_1,param_2,(undefined4 *)&stack0x0000000c);
  FUN_10005fa8(iVar1,param_1);
  FUN_1000380f((uint)param_1);
  return iVar2;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003652 FUN_10003652
 * Signature and identifiers may be inferred. Body: 10003652-10003700
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_10003652(FILE *param_1,int *param_2,uint param_3,uint param_4)

{
  uint _Size;
  undefined4 local_8;
  
  local_8 = 0;
  if ((param_3 != 4) &&
     (((param_4 < 2 || (0x7fffffff < param_4)) || ((param_3 != 0 && (param_3 != 0x40)))))) {
    return 0xffffffff;
  }
  _Size = param_4 & 0xfffffffe;
  FUN_100037bd((uint)param_1);
  FUN_1000350d((int *)param_1);
  __freebuf(param_1);
  *(ushort *)&param_1->_flag = (ushort)param_1->_flag & 0xc2f3;
  if ((param_3 & 4) == 0) {
    if (param_2 == (int *)0x0) {
      param_2 = _malloc(_Size);
      if (param_2 == (int *)0x0) {
        _DAT_1000a580 = _DAT_1000a580 + 1;
        local_8 = 0xffffffff;
        goto LAB_100036f2;
      }
      *(ushort *)&param_1->_flag = (ushort)param_1->_flag | 0x408;
    }
    else {
      param_1->_flag = param_1->_flag | 0x500;
    }
  }
  else {
    param_1->_flag = param_1->_flag | 4;
    param_2 = &param_1->_charbuf;
    _Size = 2;
  }
  param_1->_cnt = 0;
  param_1->_bufsiz = _Size;
  param_1->_base = (char *)param_2;
  param_1->_ptr = (char *)param_2;
LAB_100036f2:
  FUN_1000380f((uint)param_1);
  return local_8;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003701 initialization_table_entry_10003701
 * Signature and identifiers may be inferred. Body: 10003701-100037a8
 * Decompiler message: 
 */

void initialization_table_entry_10003701(void)

{
  int iVar1;
  undefined **ppuVar2;
  uint uVar3;
  undefined4 *puVar4;
  
  iVar1 = 0x14;
  if (DAT_1000bc60 == 0) {
    iVar1 = 0x200;
  }
  else if (0x13 < DAT_1000bc60) goto LAB_10003720;
  DAT_1000bc60 = iVar1;
LAB_10003720:
  DAT_1000ac54 = FUN_10005ffd(DAT_1000bc60,4);
  if (DAT_1000ac54 == (int *)0x0) {
    DAT_1000bc60 = 0x14;
    DAT_1000ac54 = FUN_10005ffd(0x14,4);
    if (DAT_1000ac54 == (int *)0x0) {
      __amsg_exit(0x1a);
    }
  }
  iVar1 = 0;
  ppuVar2 = &PTR_DAT_100095c8;
  do {
    *(undefined ***)(iVar1 + (int)DAT_1000ac54) = ppuVar2;
    ppuVar2 = ppuVar2 + 8;
    iVar1 = iVar1 + 4;
  } while ((int)ppuVar2 < 0x10009848);
  uVar3 = 0;
  puVar4 = &DAT_100095d8;
  do {
    iVar1 = *(int *)((&DAT_1000ab20)[(int)uVar3 >> 5] + (uVar3 & 0x1f) * 0x24);
    if ((iVar1 == -1) || (iVar1 == 0)) {
      *puVar4 = 0xffffffff;
    }
    puVar4 = puVar4 + 8;
    uVar3 = uVar3 + 1;
  } while ((int)puVar4 < 0x10009638);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100037bd FUN_100037bd
 * Signature and identifiers may be inferred. Body: 100037bd-100037eb
 * Decompiler message: 
 */

void __cdecl FUN_100037bd(uint param_1)

{
  if ((0x100095c7 < param_1) && (param_1 < 0x10009829)) {
    FUN_10004a73(((int)(param_1 + 0xefff6a38) >> 5) + 0x1c);
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x20));
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100037ec FUN_100037ec
 * Signature and identifiers may be inferred. Body: 100037ec-1000380e
 * Decompiler message: 
 */

void __cdecl FUN_100037ec(int param_1,int param_2)

{
  if (param_1 < 0x14) {
    FUN_10004a73(param_1 + 0x1c);
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_2 + 0x20));
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000380f FUN_1000380f
 * Signature and identifiers may be inferred. Body: 1000380f-1000383d
 * Decompiler message: 
 */

void __cdecl FUN_1000380f(uint param_1)

{
  if ((0x100095c7 < param_1) && (param_1 < 0x10009829)) {
    FUN_10004ad4(((int)(param_1 + 0xefff6a38) >> 5) + 0x1c);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x20));
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000383e FUN_1000383e
 * Signature and identifiers may be inferred. Body: 1000383e-10003860
 * Decompiler message: 
 */

void __cdecl FUN_1000383e(int param_1,int param_2)

{
  if (param_1 < 0x14) {
    FUN_10004ad4(param_1 + 0x1c);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_2 + 0x20));
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003861 FUN_10003861
 * Signature and identifiers may be inferred. Body: 10003861-1000388d
 * Decompiler message: 
 */

void FUN_10003861(void)

{
  if (DAT_1000ac50 != (code *)0x0) {
    (*DAT_1000ac50)();
  }
  FUN_10003965((undefined4 *)&DAT_10009008,(undefined4 *)&DAT_10009014);
  FUN_10003965((undefined4 *)&DAT_10009000,(undefined4 *)&DAT_10009004);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000388e __exit
 * Signature and identifiers may be inferred. Body: 1000388e-1000389e
 * Decompiler message: 
 */

/* Library Function - Single Match
    __exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __exit(int _Code)

{
  FUN_100038ae(_Code,1,0);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000389f FUN_1000389f
 * Signature and identifiers may be inferred. Body: 1000389f-100038ad
 * Decompiler message: 
 */

void FUN_1000389f(void)

{
  FUN_100038ae(0,0,1);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100038ae FUN_100038ae
 * Signature and identifiers may be inferred. Body: 100038ae-10003950
 * Decompiler message: 
 */

void __cdecl FUN_100038ae(UINT param_1,int param_2,int param_3)

{
  HANDLE hProcess;
  undefined4 *puVar1;
  UINT uExitCode;
  
  FUN_10003953();
  if (DAT_1000a5c4 == 1) {
    uExitCode = param_1;
    hProcess = GetCurrentProcess();
    TerminateProcess(hProcess,uExitCode);
  }
  DAT_1000a5c0 = 1;
  DAT_1000a5bc = (undefined1)param_3;
  if (param_2 == 0) {
    if ((DAT_1000ac4c != (undefined4 *)0x0) &&
       (puVar1 = (undefined4 *)(DAT_1000ac48 - 4), DAT_1000ac4c <= puVar1)) {
      do {
        if ((code *)*puVar1 != (code *)0x0) {
          (*(code *)*puVar1)();
        }
        puVar1 = puVar1 + -1;
      } while (DAT_1000ac4c <= puVar1);
    }
    FUN_10003965((undefined4 *)&DAT_10009018,(undefined4 *)&DAT_10009020);
  }
  FUN_10003965((undefined4 *)&DAT_10009024,(undefined4 *)&DAT_10009028);
  if (param_3 == 0) {
    DAT_1000a5c4 = 1;
                    /* WARNING: Subroutine does not return */
    ExitProcess(param_1);
  }
  FUN_1000395c();
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003953 FUN_10003953
 * Signature and identifiers may be inferred. Body: 10003953-1000395b
 * Decompiler message: 
 */

void FUN_10003953(void)

{
  FUN_10004a73(0xd);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000395c FUN_1000395c
 * Signature and identifiers may be inferred. Body: 1000395c-10003964
 * Decompiler message: 
 */

void FUN_1000395c(void)

{
  FUN_10004ad4(0xd);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003965 FUN_10003965
 * Signature and identifiers may be inferred. Body: 10003965-1000397e
 * Decompiler message: 
 */

void __cdecl FUN_10003965(undefined4 *param_1,undefined4 *param_2)

{
  for (; param_1 < param_2; param_1 = param_1 + 1) {
    if ((code *)*param_1 != (code *)0x0) {
      (*(code *)*param_1)();
    }
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000397f FUN_1000397f
 * Signature and identifiers may be inferred. Body: 1000397f-10003b00
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000397f(DWORD *param_1)

{
  bool bVar1;
  DWORD *pDVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  code *pcVar6;
  undefined4 *puVar7;
  DWORD local_10;
  DWORD local_c;
  
  bVar1 = false;
  if (param_1 == (DWORD *)0x2) {
    puVar7 = &DAT_1000a5c8;
    pcVar6 = DAT_1000a5c8;
LAB_10003a05:
    bVar1 = true;
    FUN_10004a73(1);
    pDVar2 = param_1;
  }
  else {
    if (((param_1 != (DWORD *)0x4) && (param_1 != (DWORD *)0x8)) && (param_1 != (DWORD *)0xb)) {
      if (param_1 == (DWORD *)0xf) {
        puVar7 = &DAT_1000a5d4;
        pcVar6 = DAT_1000a5d4;
      }
      else if (param_1 == (DWORD *)0x15) {
        puVar7 = &DAT_1000a5cc;
        pcVar6 = DAT_1000a5cc;
      }
      else {
        if (param_1 != (DWORD *)0x16) {
          return 0xffffffff;
        }
        puVar7 = &DAT_1000a5d0;
        pcVar6 = DAT_1000a5d0;
      }
      goto LAB_10003a05;
    }
    pDVar2 = FUN_100053b7();
    uVar3 = FUN_10003b01((int)param_1,pDVar2[0x14]);
    puVar7 = (undefined4 *)(uVar3 + 8);
    pcVar6 = (code *)*puVar7;
  }
  if (pcVar6 == (code *)0x1) {
    if (!bVar1) {
      return 0;
    }
    FUN_10004ad4(1);
    return 0;
  }
  if (pcVar6 == (code *)0x0) {
    if (bVar1) {
      FUN_10004ad4(1);
    }
                    /* WARNING: Subroutine does not return */
    __exit(3);
  }
  if (((param_1 == (DWORD *)0x8) || (param_1 == (DWORD *)0xb)) || (param_1 == (DWORD *)0x4)) {
    local_c = pDVar2[0x15];
    pDVar2[0x15] = 0;
    if (param_1 == (DWORD *)0x8) {
      local_10 = pDVar2[0x16];
      pDVar2[0x16] = 0x8c;
      goto LAB_10003a79;
    }
  }
  else {
LAB_10003a79:
    if (param_1 == (DWORD *)0x8) {
      if (DAT_10009bc0 < DAT_10009bc4 + DAT_10009bc0) {
        iVar4 = DAT_10009bc0 * 0xc;
        iVar5 = DAT_10009bc0;
        do {
          iVar4 = iVar4 + 0xc;
          *(undefined4 *)((pDVar2[0x14] - 4) + iVar4) = 0;
          iVar5 = iVar5 + 1;
        } while (iVar5 < DAT_10009bc4 + DAT_10009bc0);
      }
      goto LAB_10003ab7;
    }
  }
  *puVar7 = 0;
LAB_10003ab7:
  if (bVar1) {
    FUN_10004ad4(1);
  }
  if (param_1 == (DWORD *)0x8) {
    (*pcVar6)(8,pDVar2[0x16]);
  }
  else {
    (*pcVar6)(param_1);
    if ((param_1 != (DWORD *)0xb) && (param_1 != (DWORD *)0x4)) {
      return 0;
    }
  }
  pDVar2[0x15] = local_c;
  if (param_1 == (DWORD *)0x8) {
    pDVar2[0x16] = local_10;
  }
  return 0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003b01 FUN_10003b01
 * Signature and identifiers may be inferred. Body: 10003b01-10003b3d
 * Decompiler message: 
 */

uint __cdecl FUN_10003b01(int param_1,uint param_2)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = param_2;
  if (*(int *)(param_2 + 4) != param_1) {
    uVar3 = param_2;
    do {
      uVar2 = uVar3 + 0xc;
      if (param_2 + DAT_10009bcc * 0xc <= uVar2) break;
      piVar1 = (int *)(uVar3 + 0x10);
      uVar3 = uVar2;
    } while (*piVar1 != param_1);
  }
  if ((param_2 + DAT_10009bcc * 0xc <= uVar2) || (*(int *)(uVar2 + 4) != param_1)) {
    uVar2 = 0;
  }
  return uVar2;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003b3e FUN_10003b3e
 * Signature and identifiers may be inferred. Body: 10003b3e-10003bc6
 * Decompiler message: 
 */

int __cdecl FUN_10003b3e(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  HMODULE hModule;
  int iVar1;
  
  iVar1 = 0;
  if (DAT_1000a5dc == (FARPROC)0x0) {
    hModule = LoadLibraryA("user32.dll");
    if (hModule != (HMODULE)0x0) {
      DAT_1000a5dc = GetProcAddress(hModule,"MessageBoxA");
      if (DAT_1000a5dc != (FARPROC)0x0) {
        DAT_1000a5e0 = GetProcAddress(hModule,"GetActiveWindow");
        DAT_1000a5e4 = GetProcAddress(hModule,"GetLastActivePopup");
        goto LAB_10003b8d;
      }
    }
    iVar1 = 0;
  }
  else {
LAB_10003b8d:
    if (DAT_1000a5e0 != (FARPROC)0x0) {
      iVar1 = (*DAT_1000a5e0)();
      if ((iVar1 != 0) && (DAT_1000a5e4 != (FARPROC)0x0)) {
        iVar1 = (*DAT_1000a5e4)(iVar1);
      }
    }
    iVar1 = (*DAT_1000a5dc)(iVar1,param_1,param_2,param_3);
  }
  return iVar1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003bc7 FUN_10003bc7
 * Signature and identifiers may be inferred. Body: 10003bc7-10003bf3
 * Decompiler message: 
 */

char * __cdecl FUN_10003bc7(uint param_1,char *param_2,uint param_3)

{
  int iVar1;
  
  if ((param_3 == 10) && ((int)param_1 < 0)) {
    iVar1 = 1;
    param_3 = 10;
  }
  else {
    iVar1 = 0;
  }
  FUN_10003bf4(param_1,param_2,param_3,iVar1);
  return param_2;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003bf4 FUN_10003bf4
 * Signature and identifiers may be inferred. Body: 10003bf4-10003c4f
 * Decompiler message: 
 */

void __cdecl FUN_10003bf4(uint param_1,char *param_2,uint param_3,int param_4)

{
  ulonglong uVar1;
  char *pcVar2;
  char *pcVar3;
  char cVar4;
  
  pcVar2 = param_2;
  if (param_4 != 0) {
    *param_2 = '-';
    param_2 = param_2 + 1;
    param_1 = -param_1;
    pcVar2 = param_2;
  }
  do {
    pcVar3 = pcVar2;
    uVar1 = (ulonglong)param_1;
    param_1 = param_1 / param_3;
    cVar4 = (char)(uVar1 % (ulonglong)param_3);
    if ((uint)(uVar1 % (ulonglong)param_3) < 10) {
      cVar4 = cVar4 + '0';
    }
    else {
      cVar4 = cVar4 + 'W';
    }
    *pcVar3 = cVar4;
    pcVar2 = pcVar3 + 1;
  } while (param_1 != 0);
  pcVar3[1] = '\0';
  do {
    cVar4 = *pcVar3;
    *pcVar3 = *param_2;
    *param_2 = cVar4;
    pcVar3 = pcVar3 + -1;
    param_2 = param_2 + 1;
  } while (param_2 < pcVar3);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003c50 _strncat
 * Signature and identifiers may be inferred. Body: 10003c50-10003d72
 * Decompiler message: 
 */

/* Library Function - Single Match
    _strncat
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release */

char * __cdecl _strncat(char *_Dest,char *_Source,size_t _Count)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  uint *puVar6;
  
  puVar5 = (uint *)_Dest;
  if (_Count == 0) {
    return _Dest;
  }
  do {
    if (((uint)puVar5 & 3) == 0) goto LAB_10003c7a;
    uVar4 = *puVar5;
    puVar5 = (uint *)((int)puVar5 + 1);
  } while ((byte)uVar4 != 0);
  goto LAB_10003cab;
  while( true ) {
    if ((uVar4 & 0xff0000) == 0) {
      puVar6 = (uint *)((int)puVar6 + 2);
      goto LAB_10003cbb;
    }
    if ((uVar4 & 0xff000000) == 0) break;
LAB_10003c7a:
    do {
      puVar6 = puVar5;
      puVar5 = puVar6 + 1;
    } while (((*puVar6 ^ 0xffffffff ^ *puVar6 + 0x7efefeff) & 0x81010100) == 0);
    uVar4 = *puVar6;
    if ((char)uVar4 == '\0') goto LAB_10003cbb;
    if ((char)(uVar4 >> 8) == '\0') {
      puVar6 = (uint *)((int)puVar6 + 1);
      goto LAB_10003cbb;
    }
  }
LAB_10003cab:
  puVar6 = (uint *)((int)puVar5 + -1);
LAB_10003cbb:
  if (((uint)_Source & 3) == 0) {
    uVar3 = _Count >> 2;
  }
  else {
    do {
      bVar1 = (byte)*(uint *)_Source;
      uVar4 = (uint)bVar1;
      _Source = (char *)((int)_Source + 1);
      if (bVar1 == 0) goto LAB_10003d0a;
      *(byte *)puVar6 = bVar1;
      puVar6 = (uint *)((int)puVar6 + 1);
      _Count = _Count - 1;
      if (_Count == 0) goto LAB_10003d00;
    } while (((uint)_Source & 3) != 0);
    uVar3 = _Count >> 2;
  }
  do {
    if (uVar3 == 0) {
      for (uVar4 = _Count & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
        uVar3 = *(uint *)_Source;
        _Source = (char *)((int)_Source + 1);
        *(byte *)puVar6 = (byte)uVar3;
        puVar6 = (uint *)((int)puVar6 + 1);
        if ((byte)uVar3 == 0) {
          return _Dest;
        }
      }
LAB_10003d00:
      *(byte *)puVar6 = 0;
      return _Dest;
    }
    uVar2 = *(uint *)_Source;
    uVar4 = *(uint *)_Source;
    _Source = (char *)((int)_Source + 4);
    if (((uVar2 ^ 0xffffffff ^ uVar2 + 0x7efefeff) & 0x81010100) != 0) {
      if ((char)uVar4 == '\0') {
LAB_10003d0a:
        *(byte *)puVar6 = (byte)uVar4;
        return _Dest;
      }
      if ((char)(uVar4 >> 8) == '\0') {
        *(short *)puVar6 = (short)uVar4;
        return _Dest;
      }
      if ((uVar4 & 0xff0000) == 0) {
        *(short *)puVar6 = (short)uVar4;
        *(byte *)((int)puVar6 + 2) = 0;
        return _Dest;
      }
      if ((uVar4 & 0xff000000) == 0) {
        *puVar6 = uVar4;
        return _Dest;
      }
    }
    *puVar6 = uVar4;
    puVar6 = puVar6 + 1;
    uVar3 = uVar3 - 1;
  } while( true );
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003d80 _strncpy
 * Signature and identifiers may be inferred. Body: 10003d80-10003e7d
 * Decompiler message: 
 */

/* Library Function - Single Match
    _strncpy
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release */

char * __cdecl _strncpy(char *_Dest,char *_Source,size_t _Count)

{
  uint uVar1;
  uint uVar2;
  char cVar3;
  uint uVar4;
  uint *puVar5;
  
  if (_Count == 0) {
    return _Dest;
  }
  puVar5 = (uint *)_Dest;
  if (((uint)_Source & 3) != 0) {
    while( true ) {
      uVar4 = *(uint *)_Source;
      _Source = (char *)((int)_Source + 1);
      *(char *)puVar5 = (char)uVar4;
      puVar5 = (uint *)((int)puVar5 + 1);
      _Count = _Count - 1;
      if (_Count == 0) {
        return _Dest;
      }
      if ((char)uVar4 == '\0') break;
      if (((uint)_Source & 3) == 0) {
        uVar4 = _Count >> 2;
        goto joined_r0x10003dbe;
      }
    }
    do {
      if (((uint)puVar5 & 3) == 0) {
        uVar4 = _Count >> 2;
        cVar3 = '\0';
        if (uVar4 == 0) goto LAB_10003dfb;
        goto LAB_10003e69;
      }
      *(char *)puVar5 = '\0';
      puVar5 = (uint *)((int)puVar5 + 1);
      _Count = _Count - 1;
    } while (_Count != 0);
    return _Dest;
  }
  uVar4 = _Count >> 2;
  if (uVar4 != 0) {
    do {
      uVar1 = *(uint *)_Source;
      uVar2 = *(uint *)_Source;
      _Source = (char *)((int)_Source + 4);
      if (((uVar1 ^ 0xffffffff ^ uVar1 + 0x7efefeff) & 0x81010100) != 0) {
        if ((char)uVar2 == '\0') {
          *puVar5 = 0;
joined_r0x10003e65:
          while( true ) {
            uVar4 = uVar4 - 1;
            puVar5 = puVar5 + 1;
            if (uVar4 == 0) break;
LAB_10003e69:
            *puVar5 = 0;
          }
          cVar3 = '\0';
          _Count = _Count & 3;
          if (_Count != 0) goto LAB_10003dfb;
          return _Dest;
        }
        if ((char)(uVar2 >> 8) == '\0') {
          *puVar5 = uVar2 & 0xff;
          goto joined_r0x10003e65;
        }
        if ((uVar2 & 0xff0000) == 0) {
          *puVar5 = uVar2 & 0xffff;
          goto joined_r0x10003e65;
        }
        if ((uVar2 & 0xff000000) == 0) {
          *puVar5 = uVar2;
          goto joined_r0x10003e65;
        }
      }
      *puVar5 = uVar2;
      puVar5 = puVar5 + 1;
      uVar4 = uVar4 - 1;
joined_r0x10003dbe:
    } while (uVar4 != 0);
    _Count = _Count & 3;
    if (_Count == 0) {
      return _Dest;
    }
  }
  do {
    cVar3 = (char)*(uint *)_Source;
    _Source = (char *)((int)_Source + 1);
    *(char *)puVar5 = cVar3;
    puVar5 = (uint *)((int)puVar5 + 1);
    if (cVar3 == '\0') {
      while (_Count = _Count - 1, _Count != 0) {
LAB_10003dfb:
        *(char *)puVar5 = cVar3;
        puVar5 = (uint *)((int)puVar5 + 1);
      }
      return _Dest;
    }
    _Count = _Count - 1;
  } while (_Count != 0);
  return _Dest;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003e80 _strlen
 * Signature and identifiers may be inferred. Body: 10003e80-10003efa
 * Decompiler message: 
 */

/* Library Function - Single Match
    _strlen
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release */

size_t __cdecl _strlen(char *_Str)

{
  uint uVar1;
  uint *puVar2;
  uint *puVar3;
  
  puVar2 = (uint *)_Str;
  do {
    if (((uint)puVar2 & 3) == 0) goto LAB_10003ea0;
    uVar1 = *puVar2;
    puVar2 = (uint *)((int)puVar2 + 1);
  } while ((char)uVar1 != '\0');
LAB_10003ed3:
  return (size_t)((int)puVar2 + (-1 - (int)_Str));
LAB_10003ea0:
  do {
    do {
      puVar3 = puVar2;
      puVar2 = puVar3 + 1;
    } while (((*puVar3 ^ 0xffffffff ^ *puVar3 + 0x7efefeff) & 0x81010100) == 0);
    uVar1 = *puVar3;
    if ((char)uVar1 == '\0') {
      return (int)puVar3 - (int)_Str;
    }
    if ((char)(uVar1 >> 8) == '\0') {
      return (size_t)((int)puVar3 + (1 - (int)_Str));
    }
    if ((uVar1 & 0xff0000) == 0) {
      return (size_t)((int)puVar3 + (2 - (int)_Str));
    }
  } while ((uVar1 & 0xff000000) != 0);
  goto LAB_10003ed3;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003f00 FUN_10003f00
 * Signature and identifiers may be inferred. Body: 10003f00-10003f06
 * Decompiler message: 
 */

uint * __cdecl FUN_10003f00(uint *param_1,uint *param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  
  puVar4 = param_1;
  while (((uint)param_2 & 3) != 0) {
    bVar1 = (byte)*param_2;
    uVar3 = (uint)bVar1;
    param_2 = (uint *)((int)param_2 + 1);
    if (bVar1 == 0) goto LAB_10003fe8;
    *(byte *)puVar4 = bVar1;
    puVar4 = (uint *)((int)puVar4 + 1);
  }
  do {
    uVar2 = *param_2;
    uVar3 = *param_2;
    param_2 = param_2 + 1;
    if (((uVar2 ^ 0xffffffff ^ uVar2 + 0x7efefeff) & 0x81010100) != 0) {
      if ((char)uVar3 == '\0') {
LAB_10003fe8:
        *(byte *)puVar4 = (byte)uVar3;
        return param_1;
      }
      if ((char)(uVar3 >> 8) == '\0') {
        *(short *)puVar4 = (short)uVar3;
        return param_1;
      }
      if ((uVar3 & 0xff0000) == 0) {
        *(short *)puVar4 = (short)uVar3;
        *(byte *)((int)puVar4 + 2) = 0;
        return param_1;
      }
      if ((uVar3 & 0xff000000) == 0) {
        *puVar4 = uVar3;
        return param_1;
      }
    }
    *puVar4 = uVar3;
    puVar4 = puVar4 + 1;
  } while( true );
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003f10 FUN_10003f10
 * Signature and identifiers may be inferred. Body: 10003f10-10003fef
 * Decompiler message: 
 */

uint * __cdecl FUN_10003f10(uint *param_1,uint *param_2)

{
  byte bVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  uint *puVar5;
  
  puVar3 = param_1;
  do {
    if (((uint)puVar3 & 3) == 0) goto LAB_10003f2c;
    uVar4 = *puVar3;
    puVar3 = (uint *)((int)puVar3 + 1);
  } while ((byte)uVar4 != 0);
  goto LAB_10003f5f;
  while( true ) {
    if ((uVar4 & 0xff0000) == 0) {
      puVar5 = (uint *)((int)puVar5 + 2);
      goto joined_r0x10003f7b;
    }
    if ((uVar4 & 0xff000000) == 0) break;
LAB_10003f2c:
    do {
      puVar5 = puVar3;
      puVar3 = puVar5 + 1;
    } while (((*puVar5 ^ 0xffffffff ^ *puVar5 + 0x7efefeff) & 0x81010100) == 0);
    uVar4 = *puVar5;
    if ((char)uVar4 == '\0') goto joined_r0x10003f7b;
    if ((char)(uVar4 >> 8) == '\0') {
      puVar5 = (uint *)((int)puVar5 + 1);
      goto joined_r0x10003f7b;
    }
  }
LAB_10003f5f:
  puVar5 = (uint *)((int)puVar3 + -1);
joined_r0x10003f7b:
  do {
    if (((uint)param_2 & 3) == 0) {
      do {
        uVar2 = *param_2;
        uVar4 = *param_2;
        param_2 = param_2 + 1;
        if (((uVar2 ^ 0xffffffff ^ uVar2 + 0x7efefeff) & 0x81010100) != 0) {
          if ((char)uVar4 == '\0') {
LAB_10003fe8:
            *(byte *)puVar5 = (byte)uVar4;
            return param_1;
          }
          if ((char)(uVar4 >> 8) == '\0') {
            *(short *)puVar5 = (short)uVar4;
            return param_1;
          }
          if ((uVar4 & 0xff0000) == 0) {
            *(short *)puVar5 = (short)uVar4;
            *(byte *)((int)puVar5 + 2) = 0;
            return param_1;
          }
          if ((uVar4 & 0xff000000) == 0) {
            *puVar5 = uVar4;
            return param_1;
          }
        }
        *puVar5 = uVar4;
        puVar5 = puVar5 + 1;
      } while( true );
    }
    bVar1 = (byte)*param_2;
    uVar4 = (uint)bVar1;
    param_2 = (uint *)((int)param_2 + 1);
    if (bVar1 == 0) goto LAB_10003fe8;
    *(byte *)puVar5 = bVar1;
    puVar5 = (uint *)((int)puVar5 + 1);
  } while( true );
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003ff0 FUN_10003ff0
 * Signature and identifiers may be inferred. Body: 10003ff0-10004107
 * Decompiler message: 
 */

uint __cdecl FUN_10003ff0(uint param_1,int *param_2)

{
  uint uVar1;
  uint uVar2;
  char *pcVar3;
  int *piVar4;
  byte bVar5;
  undefined3 extraout_var;
  undefined *puVar6;
  int *piVar7;
  
  piVar4 = param_2;
  uVar1 = param_2[3];
  uVar2 = param_2[4];
  if (((uVar1 & 0x82) == 0) || ((uVar1 & 0x40) != 0)) {
LAB_100040fc:
    param_2[3] = uVar1 | 0x20;
  }
  else {
    if ((uVar1 & 1) != 0) {
      param_2[1] = 0;
      if ((uVar1 & 0x10) == 0) goto LAB_100040fc;
      *param_2 = param_2[2];
      param_2[3] = uVar1 & 0xfffffffe;
    }
    uVar1 = param_2[3];
    param_2[1] = 0;
    param_2 = (int *)0x0;
    piVar4[3] = uVar1 & 0xffffffef | 2;
    if (((uVar1 & 0x10c) == 0) &&
       (((piVar4 != (int *)&DAT_100095e8 && (piVar4 != (int *)&DAT_10009608)) ||
        (bVar5 = FUN_100066d1(uVar2), CONCAT31(extraout_var,bVar5) == 0)))) {
      FUN_1000668d(piVar4);
    }
    if ((*(ushort *)(piVar4 + 3) & 0x108) == 0) {
      piVar7 = (int *)0x1;
      param_2 = (int *)FUN_10005d2b(uVar2,(char *)&param_1,1);
    }
    else {
      pcVar3 = (char *)piVar4[2];
      piVar7 = (int *)(*piVar4 - (int)pcVar3);
      *piVar4 = (int)(pcVar3 + 1);
      piVar4[1] = piVar4[6] + -1;
      if ((int)piVar7 < 1) {
        if (uVar2 == 0xffffffff) {
          puVar6 = &DAT_10009928;
        }
        else {
          puVar6 = (undefined *)((&DAT_1000ab20)[(int)uVar2 >> 5] + (uVar2 & 0x1f) * 0x24);
        }
        if ((puVar6[4] & 0x20) != 0) {
          FUN_100065b5(uVar2,0,2);
        }
      }
      else {
        param_2 = (int *)FUN_10005d2b(uVar2,pcVar3,(uint)piVar7);
      }
      *(undefined1 *)piVar4[2] = (undefined1)param_1;
    }
    if (param_2 == piVar7) {
      return param_1 & 0xff;
    }
    piVar4[3] = piVar4[3] | 0x20;
  }
  return 0xffffffff;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004108 FUN_10004108
 * Signature and identifiers may be inferred. Body: 10004108-10004828
 * Decompiler message: 
 */

int __cdecl FUN_10004108(int *param_1,byte *param_2,undefined4 *param_3)

{
  byte *pbVar1;
  uint uVar2;
  WCHAR *pWVar3;
  WCHAR *pWVar4;
  undefined4 uVar5;
  short *psVar6;
  int *piVar7;
  int iVar8;
  byte bVar9;
  int iVar10;
  uint uVar11;
  undefined1 *puVar12;
  ulonglong uVar13;
  undefined8 uVar14;
  ulonglong uVar15;
  undefined1 local_24c [511];
  undefined1 local_4d;
  undefined4 local_4c;
  undefined4 local_48;
  uint local_44;
  uint local_40;
  CHAR local_3c [4];
  undefined4 local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  char local_1a;
  char local_19;
  int local_18;
  int local_14;
  undefined1 *local_10;
  WCHAR *local_c;
  uint local_8;
  
  local_34 = 0;
  bVar9 = *param_2;
  local_10 = (undefined1 *)0x0;
  local_18 = 0;
  pbVar1 = param_2;
  do {
    if ((bVar9 == 0) || (param_2 = pbVar1 + 1, local_18 < 0)) {
      return local_18;
    }
    if (((char)bVar9 < ' ') || ('x' < (char)bVar9)) {
      uVar2 = 0;
    }
    else {
      uVar2 = (byte)"GetActiveWindow"[(char)bVar9 + 8] & 0xf;
    }
    local_34 = (int)(char)(&DAT_100084a8)[uVar2 * 8 + local_34] >> 4;
    switch(local_34) {
    case 0:
switchD_10004176_caseD_0:
      local_28 = 0;
      if ((PTR_DAT_10009be8[(uint)bVar9 * 2 + 1] & 0x80) != 0) {
        FUN_10004849((int)(char)bVar9,param_1,&local_18);
        bVar9 = *param_2;
        param_2 = pbVar1 + 2;
      }
      FUN_10004849((int)(char)bVar9,param_1,&local_18);
      break;
    case 1:
      local_14 = -1;
      local_38 = 0;
      local_2c = 0;
      local_24 = 0;
      local_20 = 0;
      local_8 = 0;
      local_28 = 0;
      break;
    case 2:
      if (bVar9 == 0x20) {
        local_8 = local_8 | 2;
      }
      else if (bVar9 == 0x23) {
        local_8 = local_8 | 0x80;
      }
      else if (bVar9 == 0x2b) {
        local_8 = local_8 | 1;
      }
      else if (bVar9 == 0x2d) {
        local_8 = local_8 | 4;
      }
      else if (bVar9 == 0x30) {
        local_8 = local_8 | 8;
      }
      break;
    case 3:
      if (bVar9 == 0x2a) {
        local_24 = FUN_100048e7((int *)&param_3);
        if (local_24 < 0) {
          local_8 = local_8 | 4;
          local_24 = -local_24;
        }
      }
      else {
        local_24 = (char)bVar9 + -0x30 + local_24 * 10;
      }
      break;
    case 4:
      local_14 = 0;
      break;
    case 5:
      if (bVar9 == 0x2a) {
        local_14 = FUN_100048e7((int *)&param_3);
        if (local_14 < 0) {
          local_14 = -1;
        }
      }
      else {
        local_14 = (char)bVar9 + -0x30 + local_14 * 10;
      }
      break;
    case 6:
      if (bVar9 == 0x49) {
        if ((*param_2 != 0x36) || (pbVar1[2] != 0x34)) {
          local_34 = 0;
          goto switchD_10004176_caseD_0;
        }
        param_2 = pbVar1 + 3;
        local_8 = local_8 | 0x8000;
      }
      else if (bVar9 == 0x68) {
        local_8 = local_8 | 0x20;
      }
      else if (bVar9 == 0x6c) {
        local_8 = local_8 | 0x10;
      }
      else if (bVar9 == 0x77) {
        local_8 = local_8 | 0x800;
      }
      break;
    case 7:
      pWVar4 = local_c;
      if ((char)bVar9 < 'h') {
        if ((char)bVar9 < 'e') {
          if ((char)bVar9 < 'Y') {
            if (bVar9 == 0x58) {
LAB_10004587:
              local_30 = 7;
LAB_1000458e:
              local_10 = (undefined1 *)0x10;
              if ((local_8 & 0x80) != 0) {
                local_1a = '0';
                local_19 = (char)local_30 + 'Q';
                local_20 = 2;
              }
              goto LAB_100045f8;
            }
            if (bVar9 != 0x43) {
              if ((bVar9 != 0x45) && (bVar9 != 0x47)) {
                if (bVar9 == 0x53) {
                  if ((local_8 & 0x830) == 0) {
                    local_8 = local_8 | 0x800;
                  }
                  goto LAB_10004335;
                }
                goto LAB_10004712;
              }
              local_38 = 1;
              bVar9 = bVar9 + 0x20;
              goto LAB_10004396;
            }
            if ((local_8 & 0x830) == 0) {
              local_8 = local_8 | 0x800;
            }
LAB_100043c3:
            if ((local_8 & 0x810) == 0) {
              uVar5 = FUN_100048e7((int *)&param_3);
              local_24c[0] = (char)uVar5;
              local_10 = (undefined1 *)0x1;
            }
            else {
              uVar5 = FUN_10004904((int *)&param_3);
              local_10 = (undefined1 *)FUN_100066fa(local_24c,(WCHAR)uVar5);
              if ((int)local_10 < 0) {
                local_2c = 1;
              }
            }
            pWVar4 = (WCHAR *)local_24c;
          }
          else if (bVar9 == 0x5a) {
            psVar6 = (short *)FUN_100048e7((int *)&param_3);
            if ((psVar6 == (short *)0x0) ||
               (pWVar4 = *(WCHAR **)(psVar6 + 2), pWVar4 == (WCHAR *)0x0)) {
              local_c = (WCHAR *)PTR_DAT_10009850;
              pWVar4 = (WCHAR *)PTR_DAT_10009850;
              goto LAB_10004508;
            }
            if ((local_8 & 0x800) == 0) {
              local_28 = 0;
              local_10 = (undefined1 *)(int)*psVar6;
            }
            else {
              local_28 = 1;
              local_10 = (undefined1 *)((uint)(int)*psVar6 >> 1);
            }
          }
          else {
            if (bVar9 == 99) goto LAB_100043c3;
            if (bVar9 == 100) goto LAB_100045ed;
          }
        }
        else {
LAB_10004396:
          local_8 = local_8 | 0x40;
          pWVar4 = (WCHAR *)local_24c;
          if (local_14 < 0) {
            local_14 = 6;
          }
          else if ((local_14 == 0) && (bVar9 == 0x67)) {
            local_14 = 1;
          }
          local_4c = *param_3;
          local_48 = param_3[1];
          param_3 = param_3 + 2;
          local_c = pWVar4;
          (*(code *)PTR___fptrap_10009bd0)(&local_4c,local_24c,(int)(char)bVar9,local_14,local_38);
          uVar2 = local_8 & 0x80;
          if ((uVar2 != 0) && (local_14 == 0)) {
            (*(code *)PTR___fptrap_10009bdc)(local_24c);
          }
          if ((bVar9 == 0x67) && (uVar2 == 0)) {
            (*(code *)PTR___fptrap_10009bd4)(local_24c);
          }
          if (local_24c[0] == '-') {
            local_8 = local_8 | 0x100;
            pWVar4 = (WCHAR *)(local_24c + 1);
            local_c = pWVar4;
          }
LAB_10004508:
          local_10 = (undefined1 *)_strlen((char *)pWVar4);
          pWVar4 = local_c;
        }
      }
      else {
        if (bVar9 == 0x69) {
LAB_100045ed:
          local_8 = local_8 | 0x40;
        }
        else {
          if (bVar9 == 0x6e) {
            piVar7 = (int *)FUN_100048e7((int *)&param_3);
            if ((local_8 & 0x20) == 0) {
              *piVar7 = local_18;
            }
            else {
              *(undefined2 *)piVar7 = (undefined2)local_18;
            }
            local_2c = 1;
            break;
          }
          if (bVar9 == 0x6f) {
            local_10 = (undefined1 *)0x8;
            if ((local_8 & 0x80) != 0) {
              local_8 = local_8 | 0x200;
            }
            goto LAB_100045f8;
          }
          if (bVar9 == 0x70) {
            local_14 = 8;
            goto LAB_10004587;
          }
          if (bVar9 == 0x73) {
LAB_10004335:
            iVar10 = local_14;
            if (local_14 == -1) {
              iVar10 = 0x7fffffff;
            }
            pWVar3 = (WCHAR *)FUN_100048e7((int *)&param_3);
            if ((local_8 & 0x810) == 0) {
              pWVar4 = pWVar3;
              if (pWVar3 == (WCHAR *)0x0) {
                pWVar3 = (WCHAR *)PTR_DAT_10009850;
                pWVar4 = (WCHAR *)PTR_DAT_10009850;
              }
              for (; (iVar10 != 0 && ((char)*pWVar3 != '\0')); pWVar3 = (WCHAR *)((int)pWVar3 + 1))
              {
                iVar10 = iVar10 + -1;
              }
              local_10 = (undefined1 *)((int)pWVar3 - (int)pWVar4);
            }
            else {
              if (pWVar3 == (WCHAR *)0x0) {
                pWVar3 = (WCHAR *)PTR_DAT_10009854;
              }
              local_28 = 1;
              for (pWVar4 = pWVar3; (iVar10 != 0 && (*pWVar4 != L'\0')); pWVar4 = pWVar4 + 1) {
                iVar10 = iVar10 + -1;
              }
              local_10 = (undefined1 *)((int)pWVar4 - (int)pWVar3 >> 1);
              pWVar4 = pWVar3;
            }
            goto LAB_10004712;
          }
          if (bVar9 != 0x75) {
            if (bVar9 != 0x78) goto LAB_10004712;
            local_30 = 0x27;
            goto LAB_1000458e;
          }
        }
        local_10 = (undefined1 *)0xa;
LAB_100045f8:
        if ((local_8 & 0x8000) == 0) {
          if ((local_8 & 0x20) == 0) {
            if ((local_8 & 0x40) == 0) {
              uVar2 = FUN_100048e7((int *)&param_3);
              uVar13 = (ulonglong)uVar2;
              goto LAB_1000464b;
            }
            uVar2 = FUN_100048e7((int *)&param_3);
          }
          else if ((local_8 & 0x40) == 0) {
            uVar2 = FUN_100048e7((int *)&param_3);
            uVar2 = uVar2 & 0xffff;
          }
          else {
            uVar5 = FUN_100048e7((int *)&param_3);
            uVar2 = (uint)(short)uVar5;
          }
          uVar13 = (ulonglong)(int)uVar2;
        }
        else {
          uVar13 = FUN_100048f4((int *)&param_3);
        }
LAB_1000464b:
        iVar10 = (int)(uVar13 >> 0x20);
        if ((((local_8 & 0x40) != 0) && (iVar10 == 0 || (longlong)uVar13 < 0)) &&
           ((longlong)uVar13 < 0)) {
          local_8 = local_8 | 0x100;
          uVar13 = CONCAT44(-(iVar10 + (uint)((int)uVar13 != 0)),-(int)uVar13);
        }
        uVar2 = (uint)(uVar13 >> 0x20);
        uVar15 = uVar13 & 0xffffffff;
        if ((local_8 & 0x8000) == 0) {
          uVar2 = 0;
        }
        if (local_14 < 0) {
          local_14 = 1;
        }
        else {
          local_8 = local_8 & 0xfffffff7;
        }
        if ((int)uVar13 == 0 && uVar2 == 0) {
          local_20 = 0;
        }
        local_c = (WCHAR *)&local_4d;
        while( true ) {
          uVar11 = (uint)uVar15;
          iVar10 = local_14 + -1;
          if ((local_14 < 1) && (uVar11 == 0 && uVar2 == 0)) break;
          local_40 = (int)local_10 >> 0x1f;
          local_44 = (uint)local_10;
          local_14 = iVar10;
          uVar14 = __aullrem(uVar11,uVar2,(uint)local_10,local_40);
          iVar10 = (int)uVar14 + 0x30;
          uVar15 = __aulldiv(uVar11,uVar2,local_44,local_40);
          uVar2 = (uint)(uVar15 >> 0x20);
          if (0x39 < iVar10) {
            iVar10 = iVar10 + local_30;
          }
          pWVar4 = (WCHAR *)((int)local_c + -1);
          *(char *)local_c = (char)iVar10;
          local_c = pWVar4;
        }
        iVar8 = -(int)local_c;
        local_10 = &local_4d + iVar8;
        pWVar4 = (WCHAR *)((int)local_c + 1);
        local_14 = iVar10;
        if (((local_8 & 0x200) != 0) &&
           ((*(char *)pWVar4 != '0' || (local_10 == (undefined1 *)0x0)))) {
          *(char *)local_c = '0';
          local_10 = (undefined1 *)((int)&local_4c + iVar8);
          pWVar4 = local_c;
        }
      }
LAB_10004712:
      local_c = pWVar4;
      uVar2 = local_8;
      if (local_2c == 0) {
        if ((local_8 & 0x40) != 0) {
          if ((local_8 & 0x100) == 0) {
            if ((local_8 & 1) == 0) {
              if ((local_8 & 2) == 0) goto LAB_1000474a;
              local_1a = ' ';
            }
            else {
              local_1a = '+';
            }
          }
          else {
            local_1a = '-';
          }
          local_20 = 1;
        }
LAB_1000474a:
        iVar10 = (local_24 - local_20) - (int)local_10;
        if ((local_8 & 0xc) == 0) {
          FUN_1000487e(0x20,iVar10,param_1,&local_18);
        }
        FUN_100048af(&local_1a,local_20,param_1,&local_18);
        if (((uVar2 & 8) != 0) && ((uVar2 & 4) == 0)) {
          FUN_1000487e(0x30,iVar10,param_1,&local_18);
        }
        if ((local_28 == 0) || (puVar12 = local_10, pWVar4 = local_c, (int)local_10 < 1)) {
          FUN_100048af((char *)local_c,(int)local_10,param_1,&local_18);
        }
        else {
          do {
            puVar12 = puVar12 + -1;
            iVar8 = FUN_100066fa(local_3c,*pWVar4);
            if (iVar8 < 1) break;
            FUN_100048af(local_3c,iVar8,param_1,&local_18);
            pWVar4 = pWVar4 + 1;
          } while (puVar12 != (undefined1 *)0x0);
        }
        if ((local_8 & 4) != 0) {
          FUN_1000487e(0x20,iVar10,param_1,&local_18);
        }
      }
    }
    bVar9 = *param_2;
    pbVar1 = param_2;
  } while( true );
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004849 FUN_10004849
 * Signature and identifiers may be inferred. Body: 10004849-1000487d
 * Decompiler message: 
 */

void __cdecl FUN_10004849(uint param_1,int *param_2,int *param_3)

{
  int *piVar1;
  uint uVar2;
  
  piVar1 = param_2 + 1;
  *piVar1 = *piVar1 + -1;
  if (*piVar1 < 0) {
    uVar2 = FUN_10003ff0(param_1,param_2);
  }
  else {
    *(undefined1 *)*param_2 = (undefined1)param_1;
    *param_2 = *param_2 + 1;
    uVar2 = param_1 & 0xff;
  }
  if (uVar2 == 0xffffffff) {
    *param_3 = -1;
    return;
  }
  *param_3 = *param_3 + 1;
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000487e FUN_1000487e
 * Signature and identifiers may be inferred. Body: 1000487e-100048ae
 * Decompiler message: 
 */

void __cdecl FUN_1000487e(uint param_1,int param_2,int *param_3,int *param_4)

{
  do {
    if (param_2 < 1) {
      return;
    }
    param_2 = param_2 + -1;
    FUN_10004849(param_1,param_3,param_4);
  } while (*param_4 != -1);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100048af FUN_100048af
 * Signature and identifiers may be inferred. Body: 100048af-100048e6
 * Decompiler message: 
 */

void __cdecl FUN_100048af(char *param_1,int param_2,int *param_3,int *param_4)

{
  char cVar1;
  
  do {
    if (param_2 < 1) {
      return;
    }
    param_2 = param_2 + -1;
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    FUN_10004849((int)cVar1,param_3,param_4);
  } while (*param_4 != -1);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100048e7 FUN_100048e7
 * Signature and identifiers may be inferred. Body: 100048e7-100048f3
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100048e7(int *param_1)

{
  *param_1 = *param_1 + 4;
  return *(undefined4 *)(*param_1 + -4);
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100048f4 FUN_100048f4
 * Signature and identifiers may be inferred. Body: 100048f4-10004903
 * Decompiler message: 
 */

undefined8 __cdecl FUN_100048f4(int *param_1)

{
  *param_1 = *param_1 + 8;
  return *(undefined8 *)(*param_1 + -8);
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004904 FUN_10004904
 * Signature and identifiers may be inferred. Body: 10004904-10004911
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10004904(int *param_1)

{
  *param_1 = *param_1 + 4;
  return CONCAT22((short)((uint)*param_1 >> 0x10),*(undefined2 *)(*param_1 + -4));
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004912 FUN_10004912
 * Signature and identifiers may be inferred. Body: 10004912-1000492c
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10004912(undefined4 param_1)

{
  int iVar1;
  
  if (DAT_1000a5ec != (code *)0x0) {
    iVar1 = (*DAT_1000a5ec)(param_1);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000492d FUN_1000492d
 * Signature and identifiers may be inferred. Body: 1000492d-10004968
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000492d(int param_1)

{
  int iVar1;
  
  DAT_1000ac3c = HeapCreate((uint)(param_1 == 0),0x1000,0);
  if (DAT_1000ac3c != (HANDLE)0x0) {
    iVar1 = FUN_10004ae9();
    if (iVar1 != 0) {
      return 1;
    }
    HeapDestroy(DAT_1000ac3c);
  }
  return 0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004969 FUN_10004969
 * Signature and identifiers may be inferred. Body: 10004969-100049dd
 * Decompiler message: 
 */

void FUN_10004969(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = 0;
  if (0 < DAT_1000ac34) {
    puVar2 = (undefined4 *)((int)DAT_1000ac38 + 0xc);
    do {
      VirtualFree((LPVOID)*puVar2,0x100000,0x4000);
      VirtualFree((LPVOID)*puVar2,0,0x8000);
      HeapFree(DAT_1000ac3c,0,(LPVOID)puVar2[1]);
      puVar2 = puVar2 + 5;
      iVar1 = iVar1 + 1;
    } while (iVar1 < DAT_1000ac34);
  }
  HeapFree(DAT_1000ac3c,0,DAT_1000ac38);
  HeapDestroy(DAT_1000ac3c);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100049de FUN_100049de
 * Signature and identifiers may be inferred. Body: 100049de-10004a06
 * Decompiler message: 
 */

void FUN_100049de(void)

{
  InitializeCriticalSection((LPCRITICAL_SECTION)PTR_DAT_100098a0);
  InitializeCriticalSection((LPCRITICAL_SECTION)PTR_DAT_10009890);
  InitializeCriticalSection((LPCRITICAL_SECTION)PTR_DAT_10009880);
  InitializeCriticalSection((LPCRITICAL_SECTION)PTR_DAT_10009860);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004a07 FUN_10004a07
 * Signature and identifiers may be inferred. Body: 10004a07-10004a72
 * Decompiler message: 
 */

void FUN_10004a07(void)

{
  undefined **ppuVar1;
  
  ppuVar1 = (undefined **)&DAT_1000985c;
  do {
    if (((((LPCRITICAL_SECTION)*ppuVar1 != (LPCRITICAL_SECTION)0x0) &&
         (ppuVar1 != &PTR_DAT_100098a0)) && (ppuVar1 != &PTR_DAT_10009890)) &&
       ((ppuVar1 != &PTR_DAT_10009880 && (ppuVar1 != &PTR_DAT_10009860)))) {
      DeleteCriticalSection((LPCRITICAL_SECTION)*ppuVar1);
      FUN_100067bc(*ppuVar1);
    }
    ppuVar1 = ppuVar1 + 1;
  } while ((int)ppuVar1 < 0x1000991c);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_10009880);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_10009890);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_100098a0);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_10009860);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004a73 FUN_10004a73
 * Signature and identifiers may be inferred. Body: 10004a73-10004ad3
 * Decompiler message: 
 */

void __cdecl FUN_10004a73(int param_1)

{
  int *piVar1;
  LPCRITICAL_SECTION lpCriticalSection;
  
  piVar1 = &DAT_1000985c + param_1;
  if ((&DAT_1000985c)[param_1] == 0) {
    lpCriticalSection = _malloc(0x18);
    if (lpCriticalSection == (LPCRITICAL_SECTION)0x0) {
      __amsg_exit(0x11);
    }
    FUN_10004a73(0x11);
    if (*piVar1 == 0) {
      InitializeCriticalSection(lpCriticalSection);
      *piVar1 = (int)lpCriticalSection;
    }
    else {
      FUN_100067bc(lpCriticalSection);
    }
    FUN_10004ad4(0x11);
  }
  EnterCriticalSection((LPCRITICAL_SECTION)*piVar1);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004ad4 FUN_10004ad4
 * Signature and identifiers may be inferred. Body: 10004ad4-10004ae8
 * Decompiler message: 
 */

void __cdecl FUN_10004ad4(int param_1)

{
  LeaveCriticalSection((LPCRITICAL_SECTION)(&DAT_1000985c)[param_1]);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004ae9 FUN_10004ae9
 * Signature and identifiers may be inferred. Body: 10004ae9-10004b26
 * Decompiler message: 
 */

undefined4 FUN_10004ae9(void)

{
  DAT_1000ac38 = HeapAlloc(DAT_1000ac3c,0,0x140);
  if (DAT_1000ac38 == (LPVOID)0x0) {
    return 0;
  }
  DAT_1000ac30 = 0;
  DAT_1000ac34 = 0;
  DAT_1000ac2c = DAT_1000ac38;
  DAT_1000ac24 = 0x10;
  return 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004b27 FUN_10004b27
 * Signature and identifiers may be inferred. Body: 10004b27-10004b51
 * Decompiler message: 
 */

uint __cdecl FUN_10004b27(int param_1)

{
  uint uVar1;
  
  uVar1 = DAT_1000ac38;
  while( true ) {
    if (DAT_1000ac38 + DAT_1000ac34 * 0x14 <= uVar1) {
      return 0;
    }
    if ((uint)(param_1 - *(int *)(uVar1 + 0xc)) < 0x100000) break;
    uVar1 = uVar1 + 0x14;
  }
  return uVar1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004b52 FUN_10004b52
 * Signature and identifiers may be inferred. Body: 10004b52-10004e7c
 * Decompiler message: 
 */

void __cdecl FUN_10004b52(uint *param_1,uint param_2)

{
  char *pcVar1;
  uint *puVar2;
  int *piVar3;
  char cVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  byte bVar8;
  int *piVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  int local_10;
  
  uVar5 = param_1[4];
  iVar6 = *(int *)(param_2 - 4);
  piVar9 = (int *)(param_2 - 4);
  uVar10 = param_2 - param_1[3] >> 0xf;
  uVar7 = *(uint *)(param_2 - 8);
  local_10 = iVar6 + -1;
  piVar3 = (int *)(uVar10 * 0x204 + 0x144 + uVar5);
  uVar12 = *(uint *)(local_10 + (int)piVar9);
  if ((uVar12 & 1) == 0) {
    param_2 = ((int)uVar12 >> 4) - 1;
    if (0x3f < param_2) {
      param_2 = 0x3f;
    }
    if (*(int *)(iVar6 + 3 + (int)piVar9) == *(int *)(iVar6 + 7 + (int)piVar9)) {
      if (param_2 < 0x20) {
        pcVar1 = (char *)(param_2 + 4 + uVar5);
        uVar11 = ~(0x80000000U >> ((byte)param_2 & 0x1f));
        puVar2 = (uint *)(uVar5 + 0x44 + uVar10 * 4);
        *puVar2 = *puVar2 & uVar11;
        *pcVar1 = *pcVar1 + -1;
        if (*pcVar1 == '\0') {
          *param_1 = *param_1 & uVar11;
        }
      }
      else {
        pcVar1 = (char *)(param_2 + 4 + uVar5);
        uVar11 = ~(0x80000000U >> ((byte)param_2 - 0x20 & 0x1f));
        puVar2 = (uint *)(uVar5 + 0xc4 + uVar10 * 4);
        *puVar2 = *puVar2 & uVar11;
        *pcVar1 = *pcVar1 + -1;
        if (*pcVar1 == '\0') {
          param_1[1] = param_1[1] & uVar11;
        }
      }
    }
    *(undefined4 *)(*(int *)(iVar6 + 7 + (int)piVar9) + 4) =
         *(undefined4 *)(iVar6 + 3 + (int)piVar9);
    local_10 = local_10 + uVar12;
    *(undefined4 *)(*(int *)(iVar6 + 3 + (int)piVar9) + 8) =
         *(undefined4 *)(iVar6 + 7 + (int)piVar9);
  }
  uVar12 = (local_10 >> 4) - 1;
  if (0x3f < uVar12) {
    uVar12 = 0x3f;
  }
  if ((uVar7 & 1) == 0) {
    piVar9 = (int *)((int)piVar9 - uVar7);
    param_2 = ((int)uVar7 >> 4) - 1;
    if (0x3f < param_2) {
      param_2 = 0x3f;
    }
    local_10 = local_10 + uVar7;
    uVar12 = (local_10 >> 4) - 1;
    if (0x3f < uVar12) {
      uVar12 = 0x3f;
    }
    if (param_2 != uVar12) {
      if (piVar9[1] == piVar9[2]) {
        if (param_2 < 0x20) {
          pcVar1 = (char *)(param_2 + 4 + uVar5);
          uVar11 = ~(0x80000000U >> ((byte)param_2 & 0x1f));
          puVar2 = (uint *)(uVar5 + 0x44 + uVar10 * 4);
          *puVar2 = *puVar2 & uVar11;
          *pcVar1 = *pcVar1 + -1;
          if (*pcVar1 == '\0') {
            *param_1 = *param_1 & uVar11;
          }
        }
        else {
          pcVar1 = (char *)(param_2 + 4 + uVar5);
          uVar11 = ~(0x80000000U >> ((byte)param_2 - 0x20 & 0x1f));
          puVar2 = (uint *)(uVar5 + 0xc4 + uVar10 * 4);
          *puVar2 = *puVar2 & uVar11;
          *pcVar1 = *pcVar1 + -1;
          if (*pcVar1 == '\0') {
            param_1[1] = param_1[1] & uVar11;
          }
        }
      }
      *(int *)(piVar9[2] + 4) = piVar9[1];
      *(int *)(piVar9[1] + 8) = piVar9[2];
    }
  }
  if (((uVar7 & 1) != 0) || (param_2 != uVar12)) {
    piVar9[1] = piVar3[uVar12 * 2 + 1];
    piVar9[2] = (int)(piVar3 + uVar12 * 2);
    (piVar3 + uVar12 * 2)[1] = (int)piVar9;
    *(int **)(piVar9[1] + 8) = piVar9;
    if (piVar9[1] == piVar9[2]) {
      cVar4 = *(char *)(uVar12 + 4 + uVar5);
      *(char *)(uVar12 + 4 + uVar5) = cVar4 + '\x01';
      bVar8 = (byte)uVar12;
      if (uVar12 < 0x20) {
        if (cVar4 == '\0') {
          *param_1 = *param_1 | 0x80000000U >> (bVar8 & 0x1f);
        }
        puVar2 = (uint *)(uVar5 + 0x44 + uVar10 * 4);
        *puVar2 = *puVar2 | 0x80000000U >> (bVar8 & 0x1f);
      }
      else {
        if (cVar4 == '\0') {
          param_1[1] = param_1[1] | 0x80000000U >> (bVar8 - 0x20 & 0x1f);
        }
        puVar2 = (uint *)(uVar5 + 0xc4 + uVar10 * 4);
        *puVar2 = *puVar2 | 0x80000000U >> (bVar8 - 0x20 & 0x1f);
      }
    }
  }
  *piVar9 = local_10;
  *(int *)(local_10 + -4 + (int)piVar9) = local_10;
  *piVar3 = *piVar3 + -1;
  uVar5 = DAT_1000ac28;
  puVar2 = DAT_1000ac30;
  if ((*piVar3 == 0) && (uVar5 = uVar10, puVar2 = param_1, DAT_1000ac30 != (uint *)0x0)) {
    VirtualFree((LPVOID)(DAT_1000ac28 * 0x8000 + DAT_1000ac30[3]),0x8000,0x4000);
    DAT_1000ac30[2] = DAT_1000ac30[2] | 0x80000000U >> ((byte)DAT_1000ac28 & 0x1f);
    *(undefined4 *)(DAT_1000ac30[4] + 0xc4 + DAT_1000ac28 * 4) = 0;
    *(char *)(DAT_1000ac30[4] + 0x43) = *(char *)(DAT_1000ac30[4] + 0x43) + -1;
    if (*(char *)(DAT_1000ac30[4] + 0x43) == '\0') {
      DAT_1000ac30[1] = DAT_1000ac30[1] & 0xfffffffe;
    }
    puVar2 = param_1;
    if (DAT_1000ac30[2] == 0xffffffff) {
      VirtualFree((LPVOID)DAT_1000ac30[3],0,0x8000);
      HeapFree(DAT_1000ac3c,0,(LPVOID)DAT_1000ac30[4]);
      FUN_10006810(DAT_1000ac30,DAT_1000ac30 + 5,
                   (DAT_1000ac34 * 0x14 - (int)DAT_1000ac30) + -0x14 + DAT_1000ac38);
      DAT_1000ac34 = DAT_1000ac34 + -1;
      if (DAT_1000ac30 < param_1) {
        param_1 = param_1 + -5;
      }
      DAT_1000ac2c = DAT_1000ac38;
      puVar2 = param_1;
    }
  }
  DAT_1000ac30 = puVar2;
  DAT_1000ac28 = uVar5;
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004e7d FUN_10004e7d
 * Signature and identifiers may be inferred. Body: 10004e7d-10005185
 * Decompiler message: 
 */

int * __cdecl FUN_10004e7d(uint *param_1)

{
  char *pcVar1;
  int *piVar2;
  char cVar3;
  int *piVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  uint *puVar8;
  int iVar9;
  int *piVar10;
  uint *puVar11;
  uint *puVar12;
  uint uVar13;
  int iVar14;
  uint local_10;
  uint local_c;
  int local_8;
  
  puVar8 = DAT_1000ac38 + DAT_1000ac34 * 5;
  uVar6 = (int)param_1 + 0x17U & 0xfffffff0;
  iVar7 = ((int)((int)param_1 + 0x17U) >> 4) + -1;
  bVar5 = (byte)iVar7;
  param_1 = DAT_1000ac2c;
  if (iVar7 < 0x20) {
    local_10 = 0xffffffff >> (bVar5 & 0x1f);
    local_c = 0xffffffff;
  }
  else {
    local_c = 0xffffffff >> (bVar5 - 0x20 & 0x1f);
    local_10 = 0;
  }
  for (; (param_1 < puVar8 && ((param_1[1] & local_c) == 0 && (*param_1 & local_10) == 0));
      param_1 = param_1 + 5) {
  }
  puVar11 = DAT_1000ac38;
  if (param_1 == puVar8) {
    for (; (puVar11 < DAT_1000ac2c && ((puVar11[1] & local_c) == 0 && (*puVar11 & local_10) == 0));
        puVar11 = puVar11 + 5) {
    }
    param_1 = puVar11;
    if (puVar11 == DAT_1000ac2c) {
      for (; (puVar11 < puVar8 && (puVar11[2] == 0)); puVar11 = puVar11 + 5) {
      }
      puVar12 = DAT_1000ac38;
      param_1 = puVar11;
      if (puVar11 == puVar8) {
        for (; (puVar12 < DAT_1000ac2c && (puVar12[2] == 0)); puVar12 = puVar12 + 5) {
        }
        param_1 = puVar12;
        if ((puVar12 == DAT_1000ac2c) && (param_1 = FUN_10005186(), param_1 == (uint *)0x0)) {
          return (int *)0x0;
        }
      }
      iVar7 = FUN_10005237((int)param_1);
      *(int *)param_1[4] = iVar7;
      if (*(int *)param_1[4] == -1) {
        return (int *)0x0;
      }
    }
  }
  piVar4 = (int *)param_1[4];
  local_8 = *piVar4;
  if ((local_8 == -1) ||
     ((piVar4[local_8 + 0x31] & local_c) == 0 && (piVar4[local_8 + 0x11] & local_10) == 0)) {
    local_8 = 0;
    puVar8 = (uint *)(piVar4 + 0x11);
    if ((piVar4[0x31] & local_c) == 0 && (piVar4[0x11] & local_10) == 0) {
      do {
        puVar11 = puVar8 + 0x21;
        local_8 = local_8 + 1;
        puVar8 = puVar8 + 1;
      } while ((*puVar11 & local_c) == 0 && (local_10 & *puVar8) == 0);
    }
  }
  iVar7 = 0;
  piVar2 = piVar4 + local_8 * 0x81 + 0x51;
  local_10 = piVar4[local_8 + 0x11] & local_10;
  if (local_10 == 0) {
    local_10 = piVar4[local_8 + 0x31] & local_c;
    iVar7 = 0x20;
  }
  for (; -1 < (int)local_10; local_10 = local_10 << 1) {
    iVar7 = iVar7 + 1;
  }
  piVar10 = (int *)piVar2[iVar7 * 2 + 1];
  iVar9 = *piVar10 - uVar6;
  iVar14 = (iVar9 >> 4) + -1;
  if (0x3f < iVar14) {
    iVar14 = 0x3f;
  }
  DAT_1000ac2c = param_1;
  if (iVar14 != iVar7) {
    if (piVar10[1] == piVar10[2]) {
      if (iVar7 < 0x20) {
        pcVar1 = (char *)((int)piVar4 + iVar7 + 4);
        uVar13 = ~(0x80000000U >> ((byte)iVar7 & 0x1f));
        piVar4[local_8 + 0x11] = uVar13 & piVar4[local_8 + 0x11];
        *pcVar1 = *pcVar1 + -1;
        if (*pcVar1 == '\0') {
          *param_1 = *param_1 & uVar13;
        }
      }
      else {
        pcVar1 = (char *)((int)piVar4 + iVar7 + 4);
        uVar13 = ~(0x80000000U >> ((byte)iVar7 - 0x20 & 0x1f));
        piVar4[local_8 + 0x31] = piVar4[local_8 + 0x31] & uVar13;
        *pcVar1 = *pcVar1 + -1;
        if (*pcVar1 == '\0') {
          param_1[1] = param_1[1] & uVar13;
        }
      }
    }
    *(int *)(piVar10[2] + 4) = piVar10[1];
    *(int *)(piVar10[1] + 8) = piVar10[2];
    if (iVar9 == 0) goto LAB_10005143;
    piVar10[1] = piVar2[iVar14 * 2 + 1];
    piVar10[2] = (int)(piVar2 + iVar14 * 2);
    (piVar2 + iVar14 * 2)[1] = (int)piVar10;
    *(int **)(piVar10[1] + 8) = piVar10;
    if (piVar10[1] == piVar10[2]) {
      cVar3 = *(char *)(iVar14 + 4 + (int)piVar4);
      bVar5 = (byte)iVar14;
      if (iVar14 < 0x20) {
        *(char *)(iVar14 + 4 + (int)piVar4) = cVar3 + '\x01';
        if (cVar3 == '\0') {
          *param_1 = *param_1 | 0x80000000U >> (bVar5 & 0x1f);
        }
        piVar4[local_8 + 0x11] = piVar4[local_8 + 0x11] | 0x80000000U >> (bVar5 & 0x1f);
      }
      else {
        *(char *)(iVar14 + 4 + (int)piVar4) = cVar3 + '\x01';
        if (cVar3 == '\0') {
          param_1[1] = param_1[1] | 0x80000000U >> (bVar5 - 0x20 & 0x1f);
        }
        piVar4[local_8 + 0x31] = piVar4[local_8 + 0x31] | 0x80000000U >> (bVar5 - 0x20 & 0x1f);
      }
    }
  }
  if (iVar9 != 0) {
    *piVar10 = iVar9;
    *(int *)(iVar9 + -4 + (int)piVar10) = iVar9;
  }
LAB_10005143:
  piVar10 = (int *)((int)piVar10 + iVar9);
  *piVar10 = uVar6 + 1;
  *(uint *)((int)piVar10 + (uVar6 - 4)) = uVar6 + 1;
  iVar7 = *piVar2;
  *piVar2 = iVar7 + 1;
  if (((iVar7 == 0) && (param_1 == DAT_1000ac30)) && (local_8 == DAT_1000ac28)) {
    DAT_1000ac30 = (uint *)0x0;
  }
  *piVar4 = local_8;
  return piVar10 + 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005186 FUN_10005186
 * Signature and identifiers may be inferred. Body: 10005186-10005236
 * Decompiler message: 
 */

undefined4 * FUN_10005186(void)

{
  undefined4 *puVar1;
  LPVOID pvVar2;
  
  if (DAT_1000ac34 == DAT_1000ac24) {
    pvVar2 = HeapReAlloc(DAT_1000ac3c,0,DAT_1000ac38,(DAT_1000ac24 * 5 + 0x50) * 4);
    if (pvVar2 == (LPVOID)0x0) {
      return (undefined4 *)0x0;
    }
    DAT_1000ac24 = DAT_1000ac24 + 0x10;
    DAT_1000ac38 = pvVar2;
  }
  puVar1 = (undefined4 *)((int)DAT_1000ac38 + DAT_1000ac34 * 0x14);
  pvVar2 = HeapAlloc(DAT_1000ac3c,8,0x41c4);
  puVar1[4] = pvVar2;
  if (pvVar2 != (LPVOID)0x0) {
    pvVar2 = VirtualAlloc((LPVOID)0x0,0x100000,0x2000,4);
    puVar1[3] = pvVar2;
    if (pvVar2 != (LPVOID)0x0) {
      puVar1[2] = 0xffffffff;
      *puVar1 = 0;
      puVar1[1] = 0;
      DAT_1000ac34 = DAT_1000ac34 + 1;
      *(undefined4 *)puVar1[4] = 0xffffffff;
      return puVar1;
    }
    HeapFree(DAT_1000ac3c,0,(LPVOID)puVar1[4]);
  }
  return (undefined4 *)0x0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005237 FUN_10005237
 * Signature and identifiers may be inferred. Body: 10005237-10005331
 * Decompiler message: 
 */

int __cdecl FUN_10005237(int param_1)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  LPVOID pvVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  int *lpAddress;
  
  iVar3 = *(int *)(param_1 + 0x10);
  iVar9 = 0;
  for (iVar4 = *(int *)(param_1 + 8); -1 < iVar4; iVar4 = iVar4 << 1) {
    iVar9 = iVar9 + 1;
  }
  iVar8 = 0x3f;
  iVar4 = iVar9 * 0x204 + 0x144 + iVar3;
  iVar5 = iVar4;
  do {
    *(int *)(iVar5 + 8) = iVar5;
    *(int *)(iVar5 + 4) = iVar5;
    iVar5 = iVar5 + 8;
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  lpAddress = (int *)(iVar9 * 0x8000 + *(int *)(param_1 + 0xc));
  pvVar6 = VirtualAlloc(lpAddress,0x8000,0x1000,4);
  if (pvVar6 == (LPVOID)0x0) {
    iVar9 = -1;
  }
  else {
    if (lpAddress <= lpAddress + 0x1c00) {
      piVar7 = lpAddress + 4;
      do {
        piVar7[-2] = -1;
        piVar7[0x3fb] = -1;
        piVar7[-1] = 0xff0;
        *piVar7 = (int)(piVar7 + 0x3ff);
        piVar7[1] = (int)(piVar7 + -0x401);
        piVar7[0x3fa] = 0xff0;
        piVar1 = piVar7 + 0x3fc;
        piVar7 = piVar7 + 0x400;
      } while (piVar1 <= lpAddress + 0x1c00);
    }
    *(int **)(iVar4 + 0x1fc) = lpAddress + 3;
    lpAddress[5] = iVar4 + 0x1f8;
    *(int **)(iVar4 + 0x200) = lpAddress + 0x1c03;
    lpAddress[0x1c04] = iVar4 + 0x1f8;
    *(undefined4 *)(iVar3 + 0x44 + iVar9 * 4) = 0;
    *(undefined4 *)(iVar3 + 0xc4 + iVar9 * 4) = 1;
    cVar2 = *(char *)(iVar3 + 0x43);
    *(char *)(iVar3 + 0x43) = cVar2 + '\x01';
    if (cVar2 == '\0') {
      *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) | 1;
    }
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & ~(0x80000000U >> ((byte)iVar9 & 0x1f));
  }
  return iVar9;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005332 FUN_10005332
 * Signature and identifiers may be inferred. Body: 10005332-10005385
 * Decompiler message: 
 */

undefined4 FUN_10005332(void)

{
  DWORD *lpTlsValue;
  BOOL BVar1;
  DWORD DVar2;
  
  FUN_100049de();
  DAT_10009920 = TlsAlloc();
  if (DAT_10009920 != 0xffffffff) {
    lpTlsValue = (DWORD *)FUN_10005ffd(1,0x74);
    if (lpTlsValue != (DWORD *)0x0) {
      BVar1 = TlsSetValue(DAT_10009920,lpTlsValue);
      if (BVar1 != 0) {
        FUN_100053a4((int)lpTlsValue);
        DVar2 = GetCurrentThreadId();
        lpTlsValue[1] = 0xffffffff;
        *lpTlsValue = DVar2;
        return 1;
      }
    }
  }
  return 0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005386 FUN_10005386
 * Signature and identifiers may be inferred. Body: 10005386-100053a3
 * Decompiler message: 
 */

void FUN_10005386(void)

{
  FUN_10004a07();
  if (DAT_10009920 != 0xffffffff) {
    TlsFree(DAT_10009920);
    DAT_10009920 = 0xffffffff;
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100053a4 FUN_100053a4
 * Signature and identifiers may be inferred. Body: 100053a4-100053b6
 * Decompiler message: 
 */

void __cdecl FUN_100053a4(int param_1)

{
  *(undefined **)(param_1 + 0x50) = &DAT_10009b48;
  *(undefined4 *)(param_1 + 0x14) = 1;
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100053b7 FUN_100053b7
 * Signature and identifiers may be inferred. Body: 100053b7-1000541d
 * Decompiler message: 
 */

DWORD * FUN_100053b7(void)

{
  DWORD dwErrCode;
  DWORD *lpTlsValue;
  BOOL BVar1;
  DWORD DVar2;
  
  dwErrCode = GetLastError();
  lpTlsValue = TlsGetValue(DAT_10009920);
  if (lpTlsValue == (DWORD *)0x0) {
    lpTlsValue = (DWORD *)FUN_10005ffd(1,0x74);
    if (lpTlsValue != (DWORD *)0x0) {
      BVar1 = TlsSetValue(DAT_10009920,lpTlsValue);
      if (BVar1 != 0) {
        FUN_100053a4((int)lpTlsValue);
        DVar2 = GetCurrentThreadId();
        lpTlsValue[1] = 0xffffffff;
        *lpTlsValue = DVar2;
        goto LAB_10005412;
      }
    }
    __amsg_exit(0x10);
  }
LAB_10005412:
  SetLastError(dwErrCode);
  return lpTlsValue;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000541e FUN_1000541e
 * Signature and identifiers may be inferred. Body: 1000541e-100054bd
 * Decompiler message: 
 */

void __cdecl FUN_1000541e(LPVOID param_1)

{
  if (DAT_10009920 != 0xffffffff) {
    if ((param_1 != (LPVOID)0x0) || (param_1 = TlsGetValue(DAT_10009920), param_1 != (LPVOID)0x0)) {
      if (*(LPVOID *)((int)param_1 + 0x24) != (LPVOID)0x0) {
        FUN_100067bc(*(LPVOID *)((int)param_1 + 0x24));
      }
      if (*(LPVOID *)((int)param_1 + 0x28) != (LPVOID)0x0) {
        FUN_100067bc(*(LPVOID *)((int)param_1 + 0x28));
      }
      if (*(LPVOID *)((int)param_1 + 0x30) != (LPVOID)0x0) {
        FUN_100067bc(*(LPVOID *)((int)param_1 + 0x30));
      }
      if (*(LPVOID *)((int)param_1 + 0x38) != (LPVOID)0x0) {
        FUN_100067bc(*(LPVOID *)((int)param_1 + 0x38));
      }
      if (*(LPVOID *)((int)param_1 + 0x40) != (LPVOID)0x0) {
        FUN_100067bc(*(LPVOID *)((int)param_1 + 0x40));
      }
      if (*(LPVOID *)((int)param_1 + 0x44) != (LPVOID)0x0) {
        FUN_100067bc(*(LPVOID *)((int)param_1 + 0x44));
      }
      if (*(undefined **)((int)param_1 + 0x50) != &DAT_10009b48) {
        FUN_100067bc(*(undefined **)((int)param_1 + 0x50));
      }
      FUN_100067bc(param_1);
    }
    TlsSetValue(DAT_10009920,(LPVOID)0x0);
    return;
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100054be FUN_100054be
 * Signature and identifiers may be inferred. Body: 100054be-10005679
 * Decompiler message: 
 */

void FUN_100054be(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  DWORD DVar4;
  HANDLE hFile;
  UINT *pUVar5;
  int iVar6;
  uint uVar7;
  UINT UVar8;
  UINT UVar9;
  _STARTUPINFOA local_4c;
  byte *local_8;
  
  puVar2 = _malloc(0x480);
  if (puVar2 == (undefined4 *)0x0) {
    __amsg_exit(0x1b);
  }
  DAT_1000ac20 = 0x20;
  DAT_1000ab20 = puVar2;
  for (; puVar2 < DAT_1000ab20 + 0x120; puVar2 = puVar2 + 9) {
    *(undefined1 *)(puVar2 + 1) = 0;
    *puVar2 = 0xffffffff;
    puVar2[2] = 0;
    *(undefined1 *)((int)puVar2 + 5) = 10;
  }
  GetStartupInfoA(&local_4c);
  if ((local_4c.cbReserved2 != 0) && ((UINT *)local_4c.lpReserved2 != (UINT *)0x0)) {
    UVar8 = *(UINT *)local_4c.lpReserved2;
    pUVar5 = (UINT *)((int)local_4c.lpReserved2 + 4);
    local_8 = (byte *)((int)pUVar5 + UVar8);
    if (0x7ff < (int)UVar8) {
      UVar8 = 0x800;
    }
    UVar9 = UVar8;
    if ((int)DAT_1000ac20 < (int)UVar8) {
      puVar2 = &DAT_1000ab24;
      do {
        puVar3 = _malloc(0x480);
        UVar9 = DAT_1000ac20;
        if (puVar3 == (undefined4 *)0x0) break;
        DAT_1000ac20 = DAT_1000ac20 + 0x20;
        *puVar2 = puVar3;
        puVar1 = puVar3;
        for (; puVar3 < puVar1 + 0x120; puVar3 = puVar3 + 9) {
          *(undefined1 *)(puVar3 + 1) = 0;
          *puVar3 = 0xffffffff;
          puVar3[2] = 0;
          *(undefined1 *)((int)puVar3 + 5) = 10;
          puVar1 = (undefined4 *)*puVar2;
        }
        puVar2 = puVar2 + 1;
        UVar9 = UVar8;
      } while ((int)DAT_1000ac20 < (int)UVar8);
    }
    uVar7 = 0;
    if (0 < (int)UVar9) {
      do {
        if (((*(HANDLE *)local_8 != (HANDLE)0xffffffff) && ((*pUVar5 & 1) != 0)) &&
           (((*pUVar5 & 8) != 0 || (DVar4 = GetFileType(*(HANDLE *)local_8), DVar4 != 0)))) {
          puVar2 = (undefined4 *)((int)(&DAT_1000ab20)[(int)uVar7 >> 5] + (uVar7 & 0x1f) * 0x24);
          *puVar2 = *(undefined4 *)local_8;
          *(byte *)(puVar2 + 1) = (byte)*pUVar5;
        }
        local_8 = local_8 + 4;
        uVar7 = uVar7 + 1;
        pUVar5 = (UINT *)((int)pUVar5 + 1);
      } while ((int)uVar7 < (int)UVar9);
    }
  }
  iVar6 = 0;
  do {
    puVar2 = DAT_1000ab20 + iVar6 * 9;
    if (DAT_1000ab20[iVar6 * 9] == -1) {
      *(undefined1 *)(puVar2 + 1) = 0x81;
      if (iVar6 == 0) {
        DVar4 = 0xfffffff6;
      }
      else {
        DVar4 = 0xfffffff5 - (iVar6 != 1);
      }
      hFile = GetStdHandle(DVar4);
      if ((hFile != (HANDLE)0xffffffff) && (DVar4 = GetFileType(hFile), DVar4 != 0)) {
        *puVar2 = hFile;
        if ((DVar4 & 0xff) != 2) {
          if ((DVar4 & 0xff) == 3) {
            *(byte *)(puVar2 + 1) = *(byte *)(puVar2 + 1) | 8;
          }
          goto LAB_10005663;
        }
      }
      *(byte *)(puVar2 + 1) = *(byte *)(puVar2 + 1) | 0x40;
    }
    else {
      *(byte *)(puVar2 + 1) = *(byte *)(puVar2 + 1) | 0x80;
    }
LAB_10005663:
    iVar6 = iVar6 + 1;
    if (2 < iVar6) {
      SetHandleCount(DAT_1000ac20);
      return;
    }
  } while( true );
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000567a FUN_1000567a
 * Signature and identifiers may be inferred. Body: 1000567a-100056cd
 * Decompiler message: 
 */

void FUN_1000567a(void)

{
  LPCRITICAL_SECTION lpCriticalSection;
  uint *puVar1;
  uint uVar2;
  
  puVar1 = &DAT_1000ab20;
  do {
    uVar2 = *puVar1;
    if (uVar2 != 0) {
      if (uVar2 < uVar2 + 0x480) {
        lpCriticalSection = (LPCRITICAL_SECTION)(uVar2 + 0xc);
        do {
          if (lpCriticalSection[-1].SpinCount != 0) {
            DeleteCriticalSection(lpCriticalSection);
          }
          uVar2 = uVar2 + 0x24;
          lpCriticalSection = (LPCRITICAL_SECTION)&lpCriticalSection[1].OwningThread;
        } while (uVar2 < *puVar1 + 0x480);
      }
      FUN_100067bc((LPVOID)*puVar1);
      *puVar1 = 0;
    }
    puVar1 = puVar1 + 1;
  } while ((int)puVar1 < 0x1000ac20);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100056ce FUN_100056ce
 * Signature and identifiers may be inferred. Body: 100056ce-10005786
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_100056ce(void)

{
  char cVar1;
  size_t sVar2;
  undefined4 *puVar3;
  void *pvVar4;
  int iVar5;
  uint *puVar6;
  
  if (DAT_1000ac44 == 0) {
    FUN_10006f1d();
  }
  iVar5 = 0;
  for (puVar6 = DAT_1000a570; (char)*puVar6 != '\0'; puVar6 = (uint *)((int)puVar6 + sVar2 + 1)) {
    if ((char)*puVar6 != '=') {
      iVar5 = iVar5 + 1;
    }
    sVar2 = _strlen((char *)puVar6);
  }
  puVar3 = _malloc(iVar5 * 4 + 4);
  _DAT_1000a5a4 = puVar3;
  if (puVar3 == (undefined4 *)0x0) {
    __amsg_exit(9);
  }
  cVar1 = (char)*DAT_1000a570;
  puVar6 = DAT_1000a570;
  while (cVar1 != '\0') {
    sVar2 = _strlen((char *)puVar6);
    if ((char)*puVar6 != '=') {
      pvVar4 = _malloc(sVar2 + 1);
      *puVar3 = pvVar4;
      if (pvVar4 == (void *)0x0) {
        __amsg_exit(9);
      }
      FUN_10003f00((uint *)*puVar3,puVar6);
      puVar3 = puVar3 + 1;
    }
    puVar6 = (uint *)((int)puVar6 + sVar2 + 1);
    cVar1 = (char)*puVar6;
  }
  FUN_100067bc(DAT_1000a570);
  DAT_1000a570 = (uint *)0x0;
  *puVar3 = 0;
  _DAT_1000ac40 = 1;
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005787 FUN_10005787
 * Signature and identifiers may be inferred. Body: 10005787-1000581f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10005787(void)

{
  undefined4 *puVar1;
  byte *pbVar2;
  int local_c;
  int local_8;
  
  if (DAT_1000ac44 == 0) {
    FUN_10006f1d();
  }
  GetModuleFileNameA((HMODULE)0x0,&DAT_1000a650,0x104);
  _DAT_1000a5b4 = &DAT_1000a650;
  pbVar2 = &DAT_1000a650;
  if (*DAT_1000bc64 != 0) {
    pbVar2 = DAT_1000bc64;
  }
  FUN_10005820(pbVar2,(undefined4 *)0x0,(byte *)0x0,&local_8,&local_c);
  puVar1 = _malloc(local_c + local_8 * 4);
  if (puVar1 == (undefined4 *)0x0) {
    __amsg_exit(8);
  }
  FUN_10005820(pbVar2,puVar1,(byte *)(puVar1 + local_8),&local_8,&local_c);
  _DAT_1000a59c = puVar1;
  _DAT_1000a598 = local_8 + -1;
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005820 FUN_10005820
 * Signature and identifiers may be inferred. Body: 10005820-100059d3
 * Decompiler message: 
 */

void __cdecl FUN_10005820(byte *param_1,undefined4 *param_2,byte *param_3,int *param_4,int *param_5)

{
  byte bVar1;
  bool bVar2;
  bool bVar3;
  byte *pbVar4;
  byte *pbVar5;
  uint uVar6;
  undefined4 *puVar7;
  
  *param_5 = 0;
  *param_4 = 1;
  if (param_2 != (undefined4 *)0x0) {
    *param_2 = param_3;
    param_2 = param_2 + 1;
  }
  if (*param_1 == 0x22) {
    while( true ) {
      bVar1 = param_1[1];
      pbVar4 = param_1 + 1;
      if ((bVar1 == 0x22) || (bVar1 == 0)) break;
      if (((*(byte *)((int)&DAT_1000aa00 + bVar1 + 1) & 4) != 0) &&
         (*param_5 = *param_5 + 1, param_3 != (byte *)0x0)) {
        *param_3 = *pbVar4;
        param_3 = param_3 + 1;
        pbVar4 = param_1 + 2;
      }
      *param_5 = *param_5 + 1;
      param_1 = pbVar4;
      if (param_3 != (byte *)0x0) {
        *param_3 = *pbVar4;
        param_3 = param_3 + 1;
      }
    }
    *param_5 = *param_5 + 1;
    if (param_3 != (byte *)0x0) {
      *param_3 = 0;
      param_3 = param_3 + 1;
    }
    if (*pbVar4 == 0x22) {
      pbVar4 = param_1 + 2;
    }
  }
  else {
    do {
      *param_5 = *param_5 + 1;
      if (param_3 != (byte *)0x0) {
        *param_3 = *param_1;
        param_3 = param_3 + 1;
      }
      bVar1 = *param_1;
      pbVar4 = param_1 + 1;
      if ((*(byte *)((int)&DAT_1000aa00 + bVar1 + 1) & 4) != 0) {
        *param_5 = *param_5 + 1;
        if (param_3 != (byte *)0x0) {
          *param_3 = *pbVar4;
          param_3 = param_3 + 1;
        }
        pbVar4 = param_1 + 2;
      }
      if (bVar1 == 0x20) break;
      if (bVar1 == 0) goto LAB_100058cb;
      param_1 = pbVar4;
    } while (bVar1 != 9);
    if (bVar1 == 0) {
LAB_100058cb:
      pbVar4 = pbVar4 + -1;
    }
    else if (param_3 != (byte *)0x0) {
      param_3[-1] = 0;
    }
  }
  bVar2 = false;
  puVar7 = param_2;
  while (*pbVar4 != 0) {
    for (; (*pbVar4 == 0x20 || (*pbVar4 == 9)); pbVar4 = pbVar4 + 1) {
    }
    if (*pbVar4 == 0) break;
    if (puVar7 != (undefined4 *)0x0) {
      *puVar7 = param_3;
      puVar7 = puVar7 + 1;
      param_2 = puVar7;
    }
    *param_4 = *param_4 + 1;
    while( true ) {
      bVar3 = true;
      uVar6 = 0;
      for (; *pbVar4 == 0x5c; pbVar4 = pbVar4 + 1) {
        uVar6 = uVar6 + 1;
      }
      if (*pbVar4 == 0x22) {
        pbVar5 = pbVar4;
        if ((uVar6 & 1) == 0) {
          if ((!bVar2) || (pbVar5 = pbVar4 + 1, pbVar4[1] != 0x22)) {
            bVar3 = false;
            pbVar5 = pbVar4;
          }
          bVar2 = !bVar2;
          puVar7 = param_2;
        }
        uVar6 = uVar6 >> 1;
        pbVar4 = pbVar5;
      }
      for (; uVar6 != 0; uVar6 = uVar6 - 1) {
        if (param_3 != (byte *)0x0) {
          *param_3 = 0x5c;
          param_3 = param_3 + 1;
        }
        *param_5 = *param_5 + 1;
      }
      bVar1 = *pbVar4;
      if ((bVar1 == 0) || ((!bVar2 && ((bVar1 == 0x20 || (bVar1 == 9)))))) break;
      if (bVar3) {
        if (param_3 == (byte *)0x0) {
          if ((*(byte *)((int)&DAT_1000aa00 + bVar1 + 1) & 4) != 0) {
            pbVar4 = pbVar4 + 1;
            *param_5 = *param_5 + 1;
          }
        }
        else {
          if ((*(byte *)((int)&DAT_1000aa00 + bVar1 + 1) & 4) != 0) {
            *param_3 = bVar1;
            param_3 = param_3 + 1;
            pbVar4 = pbVar4 + 1;
            *param_5 = *param_5 + 1;
          }
          *param_3 = *pbVar4;
          param_3 = param_3 + 1;
        }
        *param_5 = *param_5 + 1;
      }
      pbVar4 = pbVar4 + 1;
    }
    if (param_3 != (byte *)0x0) {
      *param_3 = 0;
      param_3 = param_3 + 1;
    }
    *param_5 = *param_5 + 1;
  }
  if (puVar7 != (undefined4 *)0x0) {
    *puVar7 = 0;
  }
  *param_4 = *param_4 + 1;
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100059d4 FUN_100059d4
 * Signature and identifiers may be inferred. Body: 100059d4-10005b05
 * Decompiler message: 
 */

LPSTR FUN_100059d4(void)

{
  char cVar1;
  WCHAR WVar2;
  WCHAR *pWVar3;
  WCHAR *pWVar4;
  int iVar5;
  size_t _Size;
  LPSTR pCVar6;
  char *pcVar7;
  LPWCH lpWideCharStr;
  LPCH pCVar9;
  LPSTR local_8;
  char *pcVar8;
  
  lpWideCharStr = (LPWCH)0x0;
  pCVar9 = (LPCH)0x0;
  if (DAT_1000a754 == 0) {
    lpWideCharStr = GetEnvironmentStringsW();
    if (lpWideCharStr != (LPWCH)0x0) {
      DAT_1000a754 = 1;
LAB_10005a2b:
      if ((lpWideCharStr == (LPWCH)0x0) &&
         (lpWideCharStr = GetEnvironmentStringsW(), lpWideCharStr == (LPWCH)0x0)) {
        return (LPSTR)0x0;
      }
      WVar2 = *lpWideCharStr;
      pWVar4 = lpWideCharStr;
      while (WVar2 != L'\0') {
        do {
          pWVar3 = pWVar4;
          pWVar4 = pWVar3 + 1;
        } while (*pWVar4 != L'\0');
        pWVar4 = pWVar3 + 2;
        WVar2 = *pWVar4;
      }
      iVar5 = ((int)pWVar4 - (int)lpWideCharStr >> 1) + 1;
      _Size = WideCharToMultiByte(0,0,lpWideCharStr,iVar5,(LPSTR)0x0,0,(LPCSTR)0x0,(LPBOOL)0x0);
      local_8 = (LPSTR)0x0;
      if (((_Size != 0) && (pCVar6 = _malloc(_Size), pCVar6 != (LPSTR)0x0)) &&
         (iVar5 = WideCharToMultiByte(0,0,lpWideCharStr,iVar5,pCVar6,_Size,(LPCSTR)0x0,(LPBOOL)0x0),
         local_8 = pCVar6, iVar5 == 0)) {
        FUN_100067bc(pCVar6);
        local_8 = (LPSTR)0x0;
      }
      FreeEnvironmentStringsW(lpWideCharStr);
      return local_8;
    }
    pCVar9 = GetEnvironmentStrings();
    if (pCVar9 == (LPCH)0x0) {
      return (LPSTR)0x0;
    }
    DAT_1000a754 = 2;
  }
  else {
    if (DAT_1000a754 == 1) goto LAB_10005a2b;
    if (DAT_1000a754 != 2) {
      return (LPSTR)0x0;
    }
  }
  if ((pCVar9 == (LPCH)0x0) && (pCVar9 = GetEnvironmentStrings(), pCVar9 == (LPCH)0x0)) {
    return (LPSTR)0x0;
  }
  cVar1 = *pCVar9;
  pcVar7 = pCVar9;
  while (cVar1 != '\0') {
    do {
      pcVar8 = pcVar7;
      pcVar7 = pcVar8 + 1;
    } while (*pcVar7 != '\0');
    pcVar7 = pcVar8 + 2;
    cVar1 = *pcVar7;
  }
  pCVar6 = _malloc((size_t)(pcVar7 + (1 - (int)pCVar9)));
  if (pCVar6 == (LPSTR)0x0) {
    pCVar6 = (LPSTR)0x0;
  }
  else {
    FUN_10006190((undefined4 *)pCVar6,(undefined4 *)pCVar9,(uint)(pcVar7 + (1 - (int)pCVar9)));
  }
  FreeEnvironmentStringsA(pCVar9);
  return pCVar6;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005b06 FUN_10005b06
 * Signature and identifiers may be inferred. Body: 10005b06-10005b0b
 * Decompiler message: 
 */

undefined4 FUN_10005b06(void)

{
  return 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005b0c FUN_10005b0c
 * Signature and identifiers may be inferred. Body: 10005b0c-10005b44
 * Decompiler message: 
 */

void FUN_10005b0c(void)

{
  if ((DAT_1000a578 == 1) || ((DAT_1000a578 == 0 && (DAT_1000a57c == 1)))) {
    FUN_10005b45(0xfc);
    if (DAT_1000a758 != (code *)0x0) {
      (*DAT_1000a758)();
    }
    FUN_10005b45(0xff);
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005b45 FUN_10005b45
 * Signature and identifiers may be inferred. Body: 10005b45-10005c97
 * Decompiler message: 
 */

void __cdecl FUN_10005b45(DWORD param_1)

{
  undefined4 *puVar1;
  DWORD *pDVar2;
  DWORD DVar3;
  size_t sVar4;
  HANDLE hFile;
  int iVar5;
  uint *_Dest;
  undefined1 auStackY_1e3 [7];
  LPCVOID lpBuffer;
  LPOVERLAPPED lpOverlapped;
  uint local_1a8 [65];
  uint local_a4 [40];
  
  iVar5 = 0;
  pDVar2 = &DAT_10009950;
  do {
    if (param_1 == *pDVar2) break;
    pDVar2 = pDVar2 + 2;
    iVar5 = iVar5 + 1;
  } while ((int)pDVar2 < 0x100099e0);
  if (param_1 == (&DAT_10009950)[iVar5 * 2]) {
    if ((DAT_1000a578 == 1) || ((DAT_1000a578 == 0 && (DAT_1000a57c == 1)))) {
      pDVar2 = &param_1;
      puVar1 = (undefined4 *)(iVar5 * 8 + 0x10009954);
      lpOverlapped = (LPOVERLAPPED)0x0;
      sVar4 = _strlen((char *)*puVar1);
      lpBuffer = (LPCVOID)*puVar1;
      hFile = GetStdHandle(0xfffffff4);
      WriteFile(hFile,lpBuffer,sVar4,pDVar2,lpOverlapped);
    }
    else if (param_1 != 0xfc) {
      DVar3 = GetModuleFileNameA((HMODULE)0x0,(LPSTR)local_1a8,0x104);
      if (DVar3 == 0) {
        FUN_10003f00(local_1a8,(uint *)"<program name unknown>");
      }
      _Dest = local_1a8;
      sVar4 = _strlen((char *)local_1a8);
      if (0x3c < sVar4 + 1) {
        sVar4 = _strlen((char *)local_1a8);
        _Dest = (uint *)(auStackY_1e3 + sVar4);
        _strncpy((char *)_Dest,"...",3);
      }
      FUN_10003f00(local_a4,(uint *)"Runtime Error!\n\nProgram: ");
      FUN_10003f10(local_a4,_Dest);
      FUN_10003f10(local_a4,(uint *)&DAT_10008330);
      FUN_10003f10(local_a4,*(uint **)(iVar5 * 8 + 0x10009954));
      auStackY_1e3._3_4_ = 0x10005c69;
      FUN_10003b3e(local_a4,"Microsoft Visual C++ Runtime Library",0x12010);
    }
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005c98 FUN_10005c98
 * Signature and identifiers may be inferred. Body: 10005c98-10005d2a
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10005c98(uint param_1)

{
  HANDLE hFile;
  BOOL BVar1;
  DWORD DVar2;
  DWORD *pDVar3;
  int iVar4;
  undefined4 uVar5;
  
  if (DAT_1000ac20 <= param_1) {
LAB_10005d19:
    pDVar3 = FUN_1000617e();
    *pDVar3 = 9;
    return 0xffffffff;
  }
  iVar4 = (param_1 & 0x1f) * 0x24;
  if ((*(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + iVar4) & 1) == 0) goto LAB_10005d19;
  FUN_10006ffa(param_1);
  if ((*(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + iVar4) & 1) != 0) {
    hFile = (HANDLE)FUN_10006fb8(param_1);
    BVar1 = FlushFileBuffers(hFile);
    if (BVar1 == 0) {
      DVar2 = GetLastError();
    }
    else {
      DVar2 = 0;
    }
    uVar5 = 0;
    if (DVar2 == 0) goto LAB_10005d0e;
    pDVar3 = FUN_10006187();
    *pDVar3 = DVar2;
  }
  pDVar3 = FUN_1000617e();
  *pDVar3 = 9;
  uVar5 = 0xffffffff;
LAB_10005d0e:
  FUN_10007059(param_1);
  return uVar5;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005d2b FUN_10005d2b
 * Signature and identifiers may be inferred. Body: 10005d2b-10005d8f
 * Decompiler message: 
 */

int __cdecl FUN_10005d2b(uint param_1,char *param_2,uint param_3)

{
  int iVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_1000ac20) &&
     ((*(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_10006ffa(param_1);
    iVar1 = FUN_10005d90(param_1,param_2,param_3);
    FUN_10007059(param_1);
    return iVar1;
  }
  pDVar2 = FUN_1000617e();
  *pDVar2 = 9;
  pDVar2 = FUN_10006187();
  *pDVar2 = 0;
  return -1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005d90 FUN_10005d90
 * Signature and identifiers may be inferred. Body: 10005d90-10005f1a
 * Decompiler message: 
 */

int __cdecl FUN_10005d90(DWORD param_1,char *param_2,uint param_3)

{
  int *piVar1;
  char *pcVar2;
  char cVar3;
  int iVar4;
  char *pcVar5;
  BOOL BVar6;
  DWORD *pDVar7;
  char local_418 [1028];
  int local_14;
  DWORD local_10;
  DWORD local_c;
  char *local_8;
  
  local_c = 0;
  local_14 = 0;
  if (param_3 == 0) {
LAB_10005da9:
    iVar4 = 0;
  }
  else {
    piVar1 = &DAT_1000ab20 + ((int)param_1 >> 5);
    iVar4 = (param_1 & 0x1f) * 0x24;
    if ((*(byte *)(*piVar1 + 4 + iVar4) & 0x20) != 0) {
      FUN_1000661a(param_1,0,2);
    }
    if ((*(byte *)((undefined4 *)(*piVar1 + iVar4) + 1) & 0x80) == 0) {
      BVar6 = WriteFile(*(HANDLE *)(*piVar1 + iVar4),param_2,param_3,&local_10,(LPOVERLAPPED)0x0);
      if (BVar6 == 0) {
        param_1 = GetLastError();
      }
      else {
        local_c = local_10;
        param_1 = 0;
      }
LAB_10005e78:
      if (local_c != 0) {
        return local_c - local_14;
      }
      if (param_1 == 0) goto LAB_10005eea;
      if (param_1 == 5) {
        pDVar7 = FUN_1000617e();
        *pDVar7 = 9;
        pDVar7 = FUN_10006187();
        *pDVar7 = 5;
      }
      else {
        FUN_1000610b(param_1);
      }
    }
    else {
      local_8 = param_2;
      param_1 = 0;
      if (param_3 != 0) {
        do {
          pcVar5 = local_418;
          do {
            if (param_3 <= (uint)((int)local_8 - (int)param_2)) break;
            pcVar2 = local_8 + 1;
            cVar3 = *local_8;
            local_8 = pcVar2;
            if (cVar3 == '\n') {
              local_14 = local_14 + 1;
              *pcVar5 = '\r';
              pcVar5 = pcVar5 + 1;
            }
            *pcVar5 = cVar3;
            pcVar5 = pcVar5 + 1;
          } while ((int)pcVar5 - (int)local_418 < 0x400);
          BVar6 = WriteFile(*(HANDLE *)(*piVar1 + iVar4),local_418,(int)pcVar5 - (int)local_418,
                            &local_10,(LPOVERLAPPED)0x0);
          if (BVar6 == 0) {
            param_1 = GetLastError();
            goto LAB_10005e78;
          }
          local_c = local_c + local_10;
          if (((int)local_10 < (int)pcVar5 - (int)local_418) ||
             (param_3 <= (uint)((int)local_8 - (int)param_2))) goto LAB_10005e78;
        } while( true );
      }
LAB_10005eea:
      if (((*(byte *)(*piVar1 + 4 + iVar4) & 0x40) != 0) && (*param_2 == '\x1a')) goto LAB_10005da9;
      pDVar7 = FUN_1000617e();
      *pDVar7 = 0x1c;
      pDVar7 = FUN_10006187();
      *pDVar7 = 0;
    }
    iVar4 = -1;
  }
  return iVar4;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005f1b FUN_10005f1b
 * Signature and identifiers may be inferred. Body: 10005f1b-10005fa7
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_10005f1b(undefined4 *param_1)

{
  undefined4 uVar1;
  byte bVar2;
  undefined3 extraout_var;
  int iVar3;
  void *pvVar4;
  
  bVar2 = FUN_100066d1(param_1[4]);
  if (CONCAT31(extraout_var,bVar2) == 0) {
    return 0;
  }
  if (param_1 == (undefined4 *)&DAT_100095e8) {
    iVar3 = 0;
  }
  else {
    if (param_1 != (undefined4 *)&DAT_10009608) {
      return 0;
    }
    iVar3 = 1;
  }
  _DAT_1000a580 = _DAT_1000a580 + 1;
  if ((*(ushort *)(param_1 + 3) & 0x10c) != 0) {
    return 0;
  }
  if ((&DAT_1000a75c)[iVar3] == 0) {
    pvVar4 = _malloc(0x1000);
    (&DAT_1000a75c)[iVar3] = pvVar4;
    if (pvVar4 == (void *)0x0) {
      param_1[2] = param_1 + 5;
      *param_1 = param_1 + 5;
      param_1[6] = 2;
      param_1[1] = 2;
      goto LAB_10005f97;
    }
  }
  uVar1 = (&DAT_1000a75c)[iVar3];
  param_1[6] = 0x1000;
  param_1[2] = uVar1;
  *param_1 = uVar1;
  param_1[1] = 0x1000;
LAB_10005f97:
  *(ushort *)(param_1 + 3) = *(ushort *)(param_1 + 3) | 0x1102;
  return 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005fa8 FUN_10005fa8
 * Signature and identifiers may be inferred. Body: 10005fa8-10005fd1
 * Decompiler message: 
 */

void __cdecl FUN_10005fa8(int param_1,int *param_2)

{
  if ((param_1 != 0) && ((*(byte *)((int)param_2 + 0xd) & 0x10) != 0)) {
    FUN_1000350d(param_2);
    *(byte *)((int)param_2 + 0xd) = *(byte *)((int)param_2 + 0xd) & 0xee;
    param_2[6] = 0;
    *param_2 = 0;
    param_2[2] = 0;
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005fd2 __freebuf
 * Signature and identifiers may be inferred. Body: 10005fd2-10005ffc
 * Decompiler message: 
 */

/* Library Function - Single Match
    __freebuf
   
   Library: Visual Studio 2003 Release */

void __cdecl __freebuf(FILE *_File)

{
  if (((_File->_flag & 0x83U) != 0) && ((_File->_flag & 8U) != 0)) {
    FUN_100067bc(_File->_base);
    *(ushort *)&_File->_flag = (ushort)_File->_flag & 0xfbf7;
    _File->_ptr = (char *)0x0;
    _File->_base = (char *)0x0;
    _File->_cnt = 0;
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005ffd FUN_10005ffd
 * Signature and identifiers may be inferred. Body: 10005ffd-10006089
 * Decompiler message: 
 */

int * __cdecl FUN_10005ffd(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  uint *_Size;
  uint *puVar3;
  
  _Size = (uint *)(param_1 * param_2);
  puVar3 = _Size;
  if (_Size < (uint *)0xffffffe1) {
    if (_Size == (uint *)0x0) {
      puVar3 = (uint *)0x1;
    }
    puVar3 = (uint *)((int)puVar3 + 0xfU & 0xfffffff0);
  }
  do {
    if (puVar3 < (uint *)0xffffffe1) {
      if (_Size < DAT_1000991c || (int)_Size - (int)DAT_1000991c == 0) {
        FUN_10004a73(9);
        piVar1 = FUN_10004e7d(_Size);
        FUN_10004ad4(9);
        if (piVar1 != (int *)0x0) {
          _memset(piVar1,0,(size_t)_Size);
          return piVar1;
        }
      }
      piVar1 = HeapAlloc(DAT_1000ac3c,8,(SIZE_T)puVar3);
      if (piVar1 != (int *)0x0) {
        return piVar1;
      }
    }
    if (DAT_1000a5e8 == 0) {
      return (int *)0x0;
    }
    iVar2 = FUN_10004912(puVar3);
  } while (iVar2 != 0);
  return (int *)0x0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000610b FUN_1000610b
 * Signature and identifiers may be inferred. Body: 1000610b-1000617d
 * Decompiler message: 
 */

void __cdecl FUN_1000610b(uint param_1)

{
  DWORD *pDVar1;
  uint *puVar2;
  int iVar3;
  
  pDVar1 = FUN_10006187();
  iVar3 = 0;
  *pDVar1 = param_1;
  puVar2 = &DAT_100099e0;
  do {
    if (param_1 == *puVar2) {
      pDVar1 = FUN_1000617e();
      *pDVar1 = *(DWORD *)(iVar3 * 8 + 0x100099e4);
      return;
    }
    puVar2 = puVar2 + 2;
    iVar3 = iVar3 + 1;
  } while ((int)puVar2 < 0x10009b48);
  if ((0x12 < param_1) && (param_1 < 0x25)) {
    pDVar1 = FUN_1000617e();
    *pDVar1 = 0xd;
    return;
  }
  if ((0xbb < param_1) && (param_1 < 0xcb)) {
    pDVar1 = FUN_1000617e();
    *pDVar1 = 8;
    return;
  }
  pDVar1 = FUN_1000617e();
  *pDVar1 = 0x16;
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000617e FUN_1000617e
 * Signature and identifiers may be inferred. Body: 1000617e-10006186
 * Decompiler message: 
 */

DWORD * FUN_1000617e(void)

{
  DWORD *pDVar1;
  
  pDVar1 = FUN_100053b7();
  return pDVar1 + 2;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006187 FUN_10006187
 * Signature and identifiers may be inferred. Body: 10006187-1000618f
 * Decompiler message: 
 */

DWORD * FUN_10006187(void)

{
  DWORD *pDVar1;
  
  pDVar1 = FUN_100053b7();
  return pDVar1 + 3;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006190 FUN_10006190
 * Signature and identifiers may be inferred. Body: 10006190-100061ea;100061ec-100061f2;10006200-10006228;1000622c-1000624e;10006250-10006268;1000628c-100062d5;100062e8-100062ee;100062f0-100062fa;100062fc-1000630c;10006310-10006326;10006328-1000634d;10006350-10006358;1000635c-1000637a;10006388-100063a4;100063a8-100063ce;100063d0-10006400;10006424-1000646d;10006480-10006486;10006488-10006494;10006498-100064aa;100064ac-100064c4
 * Decompiler message: 
 */

undefined4 * __cdecl FUN_10006190(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  if ((param_2 < param_1) && (param_1 < (undefined4 *)(param_3 + (int)param_2))) {
    puVar3 = (undefined4 *)((param_3 - 4) + (int)param_2);
    puVar4 = (undefined4 *)((param_3 - 4) + (int)param_1);
    if (((uint)puVar4 & 3) == 0) {
      uVar1 = param_3 >> 2;
      uVar2 = param_3 & 3;
      if (7 < uVar1) {
        for (; uVar1 != 0; uVar1 = uVar1 - 1) {
          *puVar4 = *puVar3;
          puVar3 = puVar3 + -1;
          puVar4 = puVar4 + -1;
        }
        switch(uVar2) {
        case 0:
          return param_1;
        case 2:
          goto switchD_10006347_caseD_2;
        case 3:
          goto switchD_10006347_caseD_3;
        }
        goto switchD_10006347_caseD_1;
      }
    }
    else {
      switch(param_3) {
      case 0:
        goto switchD_10006347_caseD_0;
      case 1:
        goto switchD_10006347_caseD_1;
      case 2:
        goto switchD_10006347_caseD_2;
      case 3:
        goto switchD_10006347_caseD_3;
      default:
        uVar1 = param_3 - ((uint)puVar4 & 3);
        switch((uint)puVar4 & 3) {
        case 1:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          puVar3 = (undefined4 *)((int)puVar3 + -1);
          uVar1 = uVar1 >> 2;
          puVar4 = (undefined4 *)((int)puVar4 - 1);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return param_1;
            case 2:
              goto switchD_10006347_caseD_2;
            case 3:
              goto switchD_10006347_caseD_3;
            }
            goto switchD_10006347_caseD_1;
          }
          break;
        case 2:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          uVar1 = uVar1 >> 2;
          *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
          puVar3 = (undefined4 *)((int)puVar3 + -2);
          puVar4 = (undefined4 *)((int)puVar4 - 2);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return param_1;
            case 2:
              goto switchD_10006347_caseD_2;
            case 3:
              goto switchD_10006347_caseD_3;
            }
            goto switchD_10006347_caseD_1;
          }
          break;
        case 3:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
          uVar1 = uVar1 >> 2;
          *(undefined1 *)((int)puVar4 + 1) = *(undefined1 *)((int)puVar3 + 1);
          puVar3 = (undefined4 *)((int)puVar3 + -3);
          puVar4 = (undefined4 *)((int)puVar4 - 3);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return param_1;
            case 2:
              goto switchD_10006347_caseD_2;
            case 3:
              goto switchD_10006347_caseD_3;
            }
            goto switchD_10006347_caseD_1;
          }
        }
      }
    }
    switch(uVar1) {
    case 7:
      puVar4[7 - uVar1] = puVar3[7 - uVar1];
    case 6:
      puVar4[6 - uVar1] = puVar3[6 - uVar1];
    case 5:
      puVar4[5 - uVar1] = puVar3[5 - uVar1];
    case 4:
      puVar4[4 - uVar1] = puVar3[4 - uVar1];
    case 3:
      puVar4[3 - uVar1] = puVar3[3 - uVar1];
    case 2:
      puVar4[2 - uVar1] = puVar3[2 - uVar1];
    case 1:
      puVar4[1 - uVar1] = puVar3[1 - uVar1];
      puVar3 = puVar3 + -uVar1;
      puVar4 = puVar4 + -uVar1;
    }
    switch(uVar2) {
    case 1:
switchD_10006347_caseD_1:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      return param_1;
    case 2:
switchD_10006347_caseD_2:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      return param_1;
    case 3:
switchD_10006347_caseD_3:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      *(undefined1 *)((int)puVar4 + 1) = *(undefined1 *)((int)puVar3 + 1);
      return param_1;
    }
switchD_10006347_caseD_0:
    return param_1;
  }
  puVar3 = param_1;
  if (((uint)param_1 & 3) == 0) {
    uVar1 = param_3 >> 2;
    uVar2 = param_3 & 3;
    if (7 < uVar1) {
      for (; uVar1 != 0; uVar1 = uVar1 - 1) {
        *puVar3 = *param_2;
        param_2 = param_2 + 1;
        puVar3 = puVar3 + 1;
      }
      switch(uVar2) {
      case 0:
        return param_1;
      case 2:
        goto switchD_100061c5_caseD_2;
      case 3:
        goto switchD_100061c5_caseD_3;
      }
      goto switchD_100061c5_caseD_1;
    }
  }
  else {
    switch(param_3) {
    case 0:
      goto switchD_100061c5_caseD_0;
    case 1:
      goto switchD_100061c5_caseD_1;
    case 2:
      goto switchD_100061c5_caseD_2;
    case 3:
      goto switchD_100061c5_caseD_3;
    default:
      uVar1 = (param_3 - 4) + ((uint)param_1 & 3);
      switch((uint)param_1 & 3) {
      case 1:
        uVar2 = uVar1 & 3;
        *(undefined1 *)param_1 = *(undefined1 *)param_2;
        *(undefined1 *)((int)param_1 + 1) = *(undefined1 *)((int)param_2 + 1);
        uVar1 = uVar1 >> 2;
        *(undefined1 *)((int)param_1 + 2) = *(undefined1 *)((int)param_2 + 2);
        param_2 = (undefined4 *)((int)param_2 + 3);
        puVar3 = (undefined4 *)((int)param_1 + 3);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *param_2;
            param_2 = param_2 + 1;
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return param_1;
          case 2:
            goto switchD_100061c5_caseD_2;
          case 3:
            goto switchD_100061c5_caseD_3;
          }
          goto switchD_100061c5_caseD_1;
        }
        break;
      case 2:
        uVar2 = uVar1 & 3;
        *(undefined1 *)param_1 = *(undefined1 *)param_2;
        uVar1 = uVar1 >> 2;
        *(undefined1 *)((int)param_1 + 1) = *(undefined1 *)((int)param_2 + 1);
        param_2 = (undefined4 *)((int)param_2 + 2);
        puVar3 = (undefined4 *)((int)param_1 + 2);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *param_2;
            param_2 = param_2 + 1;
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return param_1;
          case 2:
            goto switchD_100061c5_caseD_2;
          case 3:
            goto switchD_100061c5_caseD_3;
          }
          goto switchD_100061c5_caseD_1;
        }
        break;
      case 3:
        uVar2 = uVar1 & 3;
        *(undefined1 *)param_1 = *(undefined1 *)param_2;
        param_2 = (undefined4 *)((int)param_2 + 1);
        uVar1 = uVar1 >> 2;
        puVar3 = (undefined4 *)((int)param_1 + 1);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *param_2;
            param_2 = param_2 + 1;
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return param_1;
          case 2:
            goto switchD_100061c5_caseD_2;
          case 3:
            goto switchD_100061c5_caseD_3;
          }
          goto switchD_100061c5_caseD_1;
        }
      }
    }
  }
  switch(uVar1) {
  case 7:
    puVar3[uVar1 - 7] = param_2[uVar1 - 7];
  case 6:
    puVar3[uVar1 - 6] = param_2[uVar1 - 6];
  case 5:
    puVar3[uVar1 - 5] = param_2[uVar1 - 5];
  case 4:
    puVar3[uVar1 - 4] = param_2[uVar1 - 4];
  case 3:
    puVar3[uVar1 - 3] = param_2[uVar1 - 3];
  case 2:
    puVar3[uVar1 - 2] = param_2[uVar1 - 2];
  case 1:
    puVar3[uVar1 - 1] = param_2[uVar1 - 1];
    param_2 = param_2 + uVar1;
    puVar3 = puVar3 + uVar1;
  }
  switch(uVar2) {
  case 1:
switchD_100061c5_caseD_1:
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    return param_1;
  case 2:
switchD_100061c5_caseD_2:
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    *(undefined1 *)((int)puVar3 + 1) = *(undefined1 *)((int)param_2 + 1);
    return param_1;
  case 3:
switchD_100061c5_caseD_3:
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    *(undefined1 *)((int)puVar3 + 1) = *(undefined1 *)((int)param_2 + 1);
    *(undefined1 *)((int)puVar3 + 2) = *(undefined1 *)((int)param_2 + 2);
    return param_1;
  }
switchD_100061c5_caseD_0:
  return param_1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100064d0 __aulldiv
 * Signature and identifiers may be inferred. Body: 100064d0-10006537
 * Decompiler message: 
 */

/* Library Function - Single Match
    __aulldiv
   
   Library: Visual Studio */

undefined8 __aulldiv(uint param_1,uint param_2,uint param_3,uint param_4)

{
  ulonglong uVar1;
  longlong lVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar6;
  
  uVar9 = param_1;
  uVar6 = param_4;
  uVar7 = param_2;
  uVar3 = param_3;
  if (param_4 == 0) {
    uVar3 = param_2 / param_3;
    iVar4 = (int)(((ulonglong)param_2 % (ulonglong)param_3 << 0x20 | (ulonglong)param_1) /
                 (ulonglong)param_3);
  }
  else {
    do {
      uVar5 = uVar6 >> 1;
      uVar3 = (uint)(CONCAT14((uVar6 & 1) != 0,uVar3) >> 1);
      uVar8 = uVar7 >> 1;
      uVar9 = (uint)(CONCAT14((uVar7 & 1) != 0,uVar9) >> 1);
      uVar6 = uVar5;
      uVar7 = uVar8;
    } while (uVar5 != 0);
    uVar1 = CONCAT44(uVar8,uVar9) / (ulonglong)uVar3;
    iVar4 = (int)uVar1;
    lVar2 = (ulonglong)param_3 * (uVar1 & 0xffffffff);
    uVar3 = (uint)((ulonglong)lVar2 >> 0x20);
    uVar9 = uVar3 + iVar4 * param_4;
    if (((CARRY4(uVar3,iVar4 * param_4)) || (param_2 < uVar9)) ||
       ((param_2 <= uVar9 && (param_1 < (uint)lVar2)))) {
      iVar4 = iVar4 + -1;
    }
    uVar3 = 0;
  }
  return CONCAT44(uVar3,iVar4);
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006540 __aullrem
 * Signature and identifiers may be inferred. Body: 10006540-100065b4
 * Decompiler message: 
 */

/* Library Function - Single Match
    __aullrem
   
   Library: Visual Studio */

undefined8 __aullrem(uint param_1,uint param_2,uint param_3,uint param_4)

{
  ulonglong uVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  bool bVar11;
  
  uVar4 = param_1;
  uVar9 = param_4;
  uVar10 = param_2;
  uVar3 = param_3;
  if (param_4 == 0) {
    iVar6 = (int)(((ulonglong)param_2 % (ulonglong)param_3 << 0x20 | (ulonglong)param_1) %
                 (ulonglong)param_3);
    iVar7 = 0;
  }
  else {
    do {
      uVar5 = uVar9 >> 1;
      uVar3 = (uint)(CONCAT14((uVar9 & 1) != 0,uVar3) >> 1);
      uVar8 = uVar10 >> 1;
      uVar4 = (uint)(CONCAT14((uVar10 & 1) != 0,uVar4) >> 1);
      uVar9 = uVar5;
      uVar10 = uVar8;
    } while (uVar5 != 0);
    uVar1 = CONCAT44(uVar8,uVar4) / (ulonglong)uVar3;
    uVar3 = (int)uVar1 * param_4;
    lVar2 = (uVar1 & 0xffffffff) * (ulonglong)param_3;
    uVar9 = (uint)((ulonglong)lVar2 >> 0x20);
    uVar4 = (uint)lVar2;
    uVar10 = uVar9 + uVar3;
    if (((CARRY4(uVar9,uVar3)) || (param_2 < uVar10)) || ((param_2 <= uVar10 && (param_1 < uVar4))))
    {
      bVar11 = uVar4 < param_3;
      uVar4 = uVar4 - param_3;
      uVar10 = (uVar10 - param_4) - (uint)bVar11;
    }
    iVar6 = -(uVar4 - param_1);
    iVar7 = -(uint)(uVar4 - param_1 != 0) - ((uVar10 - param_2) - (uint)(uVar4 < param_1));
  }
  return CONCAT44(iVar7,iVar6);
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100065b5 FUN_100065b5
 * Signature and identifiers may be inferred. Body: 100065b5-10006619
 * Decompiler message: 
 */

DWORD __cdecl FUN_100065b5(uint param_1,LONG param_2,DWORD param_3)

{
  DWORD DVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_1000ac20) &&
     ((*(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_10006ffa(param_1);
    DVar1 = FUN_1000661a(param_1,param_2,param_3);
    FUN_10007059(param_1);
    return DVar1;
  }
  pDVar2 = FUN_1000617e();
  *pDVar2 = 9;
  pDVar2 = FUN_10006187();
  *pDVar2 = 0;
  return 0xffffffff;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000661a FUN_1000661a
 * Signature and identifiers may be inferred. Body: 1000661a-1000668c
 * Decompiler message: 
 */

DWORD __cdecl FUN_1000661a(uint param_1,LONG param_2,DWORD param_3)

{
  byte *pbVar1;
  HANDLE hFile;
  DWORD *pDVar2;
  DWORD DVar3;
  uint uVar4;
  
  hFile = (HANDLE)FUN_10006fb8(param_1);
  if (hFile == (HANDLE)0xffffffff) {
    pDVar2 = FUN_1000617e();
    *pDVar2 = 9;
  }
  else {
    DVar3 = SetFilePointer(hFile,param_2,(PLONG)0x0,param_3);
    if (DVar3 == 0xffffffff) {
      uVar4 = GetLastError();
    }
    else {
      uVar4 = 0;
    }
    if (uVar4 == 0) {
      pbVar1 = (byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24);
      *pbVar1 = *pbVar1 & 0xfd;
      return DVar3;
    }
    FUN_1000610b(uVar4);
  }
  return 0xffffffff;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000668d FUN_1000668d
 * Signature and identifiers may be inferred. Body: 1000668d-100066d0
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_1000668d(undefined4 *param_1)

{
  void *pvVar1;
  
  _DAT_1000a580 = _DAT_1000a580 + 1;
  pvVar1 = _malloc(0x1000);
  param_1[2] = pvVar1;
  if (pvVar1 == (void *)0x0) {
    param_1[3] = param_1[3] | 4;
    param_1[2] = param_1 + 5;
    param_1[6] = 2;
  }
  else {
    param_1[3] = param_1[3] | 8;
    param_1[6] = 0x1000;
  }
  param_1[1] = 0;
  *param_1 = param_1[2];
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100066d1 FUN_100066d1
 * Signature and identifiers may be inferred. Body: 100066d1-100066f9
 * Decompiler message: 
 */

byte __cdecl FUN_100066d1(uint param_1)

{
  if (DAT_1000ac20 <= param_1) {
    return 0;
  }
  return *(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 0x40;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100066fa FUN_100066fa
 * Signature and identifiers may be inferred. Body: 100066fa-10006752
 * Decompiler message: 
 */

int __cdecl FUN_100066fa(LPSTR param_1,WCHAR param_2)

{
  int iVar1;
  bool bVar2;
  
  InterlockedIncrement((LONG *)&DAT_1000a8dc);
  bVar2 = DAT_1000a8d8 != 0;
  if (bVar2) {
    InterlockedDecrement((LONG *)&DAT_1000a8dc);
    FUN_10004a73(0x13);
  }
  iVar1 = FUN_10006753(param_1,param_2);
  if (bVar2) {
    FUN_10004ad4(0x13);
  }
  else {
    InterlockedDecrement((LONG *)&DAT_1000a8dc);
  }
  return iVar1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006753 FUN_10006753
 * Signature and identifiers may be inferred. Body: 10006753-100067bb
 * Decompiler message: 
 */

int __cdecl FUN_10006753(LPSTR param_1,WCHAR param_2)

{
  LPSTR lpMultiByteStr;
  int iVar1;
  DWORD *pDVar2;
  
  lpMultiByteStr = param_1;
  if (param_1 == (LPSTR)0x0) {
    return 0;
  }
  if (DAT_1000a77c == 0) {
    if ((ushort)param_2 < 0x100) {
      *param_1 = (CHAR)param_2;
      return 1;
    }
  }
  else {
    param_1 = (LPSTR)0x0;
    iVar1 = WideCharToMultiByte(DAT_1000a78c,0x220,&param_2,1,lpMultiByteStr,DAT_1000a00c,
                                (LPCSTR)0x0,(LPBOOL)&param_1);
    if ((iVar1 != 0) && (param_1 == (LPSTR)0x0)) {
      return iVar1;
    }
  }
  pDVar2 = FUN_1000617e();
  *pDVar2 = 0x2a;
  return -1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100067bc FUN_100067bc
 * Signature and identifiers may be inferred. Body: 100067bc-10006803
 * Decompiler message: 
 */

void __cdecl FUN_100067bc(LPVOID param_1)

{
  uint *puVar1;
  
  if (param_1 != (LPVOID)0x0) {
    FUN_10004a73(9);
    puVar1 = (uint *)FUN_10004b27((int)param_1);
    if (puVar1 != (uint *)0x0) {
      FUN_10004b52(puVar1,(uint)param_1);
      FUN_10004ad4(9);
      return;
    }
    FUN_10004ad4(9);
    HeapFree(DAT_1000ac3c,0,param_1);
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006810 FUN_10006810
 * Signature and identifiers may be inferred. Body: 10006810-1000686a;1000686c-10006872;10006880-100068a8;100068ac-100068ce;100068d0-100068e8;1000690c-10006955;10006968-1000696e;10006970-1000697a;1000697c-1000698c;10006990-100069a6;100069a8-100069cd;100069d0-100069d8;100069dc-100069fa;10006a08-10006a24;10006a28-10006a4e;10006a50-10006a80;10006aa4-10006aed;10006b00-10006b06;10006b08-10006b14;10006b18-10006b2a;10006b2c-10006b44
 * Decompiler message: 
 */

undefined4 * __cdecl FUN_10006810(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  if ((param_2 < param_1) && (param_1 < (undefined4 *)(param_3 + (int)param_2))) {
    puVar3 = (undefined4 *)((param_3 - 4) + (int)param_2);
    puVar4 = (undefined4 *)((param_3 - 4) + (int)param_1);
    if (((uint)puVar4 & 3) == 0) {
      uVar1 = param_3 >> 2;
      uVar2 = param_3 & 3;
      if (7 < uVar1) {
        for (; uVar1 != 0; uVar1 = uVar1 - 1) {
          *puVar4 = *puVar3;
          puVar3 = puVar3 + -1;
          puVar4 = puVar4 + -1;
        }
        switch(uVar2) {
        case 0:
          return param_1;
        case 2:
          goto switchD_100069c7_caseD_2;
        case 3:
          goto switchD_100069c7_caseD_3;
        }
        goto switchD_100069c7_caseD_1;
      }
    }
    else {
      switch(param_3) {
      case 0:
        goto switchD_100069c7_caseD_0;
      case 1:
        goto switchD_100069c7_caseD_1;
      case 2:
        goto switchD_100069c7_caseD_2;
      case 3:
        goto switchD_100069c7_caseD_3;
      default:
        uVar1 = param_3 - ((uint)puVar4 & 3);
        switch((uint)puVar4 & 3) {
        case 1:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          puVar3 = (undefined4 *)((int)puVar3 + -1);
          uVar1 = uVar1 >> 2;
          puVar4 = (undefined4 *)((int)puVar4 - 1);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return param_1;
            case 2:
              goto switchD_100069c7_caseD_2;
            case 3:
              goto switchD_100069c7_caseD_3;
            }
            goto switchD_100069c7_caseD_1;
          }
          break;
        case 2:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          uVar1 = uVar1 >> 2;
          *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
          puVar3 = (undefined4 *)((int)puVar3 + -2);
          puVar4 = (undefined4 *)((int)puVar4 - 2);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return param_1;
            case 2:
              goto switchD_100069c7_caseD_2;
            case 3:
              goto switchD_100069c7_caseD_3;
            }
            goto switchD_100069c7_caseD_1;
          }
          break;
        case 3:
          uVar2 = uVar1 & 3;
          *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
          *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
          uVar1 = uVar1 >> 2;
          *(undefined1 *)((int)puVar4 + 1) = *(undefined1 *)((int)puVar3 + 1);
          puVar3 = (undefined4 *)((int)puVar3 + -3);
          puVar4 = (undefined4 *)((int)puVar4 - 3);
          if (7 < uVar1) {
            for (; uVar1 != 0; uVar1 = uVar1 - 1) {
              *puVar4 = *puVar3;
              puVar3 = puVar3 + -1;
              puVar4 = puVar4 + -1;
            }
            switch(uVar2) {
            case 0:
              return param_1;
            case 2:
              goto switchD_100069c7_caseD_2;
            case 3:
              goto switchD_100069c7_caseD_3;
            }
            goto switchD_100069c7_caseD_1;
          }
        }
      }
    }
    switch(uVar1) {
    case 7:
      puVar4[7 - uVar1] = puVar3[7 - uVar1];
    case 6:
      puVar4[6 - uVar1] = puVar3[6 - uVar1];
    case 5:
      puVar4[5 - uVar1] = puVar3[5 - uVar1];
    case 4:
      puVar4[4 - uVar1] = puVar3[4 - uVar1];
    case 3:
      puVar4[3 - uVar1] = puVar3[3 - uVar1];
    case 2:
      puVar4[2 - uVar1] = puVar3[2 - uVar1];
    case 1:
      puVar4[1 - uVar1] = puVar3[1 - uVar1];
      puVar3 = puVar3 + -uVar1;
      puVar4 = puVar4 + -uVar1;
    }
    switch(uVar2) {
    case 1:
switchD_100069c7_caseD_1:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      return param_1;
    case 2:
switchD_100069c7_caseD_2:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      return param_1;
    case 3:
switchD_100069c7_caseD_3:
      *(undefined1 *)((int)puVar4 + 3) = *(undefined1 *)((int)puVar3 + 3);
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      *(undefined1 *)((int)puVar4 + 1) = *(undefined1 *)((int)puVar3 + 1);
      return param_1;
    }
switchD_100069c7_caseD_0:
    return param_1;
  }
  puVar3 = param_1;
  if (((uint)param_1 & 3) == 0) {
    uVar1 = param_3 >> 2;
    uVar2 = param_3 & 3;
    if (7 < uVar1) {
      for (; uVar1 != 0; uVar1 = uVar1 - 1) {
        *puVar3 = *param_2;
        param_2 = param_2 + 1;
        puVar3 = puVar3 + 1;
      }
      switch(uVar2) {
      case 0:
        return param_1;
      case 2:
        goto switchD_10006845_caseD_2;
      case 3:
        goto switchD_10006845_caseD_3;
      }
      goto switchD_10006845_caseD_1;
    }
  }
  else {
    switch(param_3) {
    case 0:
      goto switchD_10006845_caseD_0;
    case 1:
      goto switchD_10006845_caseD_1;
    case 2:
      goto switchD_10006845_caseD_2;
    case 3:
      goto switchD_10006845_caseD_3;
    default:
      uVar1 = (param_3 - 4) + ((uint)param_1 & 3);
      switch((uint)param_1 & 3) {
      case 1:
        uVar2 = uVar1 & 3;
        *(undefined1 *)param_1 = *(undefined1 *)param_2;
        *(undefined1 *)((int)param_1 + 1) = *(undefined1 *)((int)param_2 + 1);
        uVar1 = uVar1 >> 2;
        *(undefined1 *)((int)param_1 + 2) = *(undefined1 *)((int)param_2 + 2);
        param_2 = (undefined4 *)((int)param_2 + 3);
        puVar3 = (undefined4 *)((int)param_1 + 3);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *param_2;
            param_2 = param_2 + 1;
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return param_1;
          case 2:
            goto switchD_10006845_caseD_2;
          case 3:
            goto switchD_10006845_caseD_3;
          }
          goto switchD_10006845_caseD_1;
        }
        break;
      case 2:
        uVar2 = uVar1 & 3;
        *(undefined1 *)param_1 = *(undefined1 *)param_2;
        uVar1 = uVar1 >> 2;
        *(undefined1 *)((int)param_1 + 1) = *(undefined1 *)((int)param_2 + 1);
        param_2 = (undefined4 *)((int)param_2 + 2);
        puVar3 = (undefined4 *)((int)param_1 + 2);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *param_2;
            param_2 = param_2 + 1;
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return param_1;
          case 2:
            goto switchD_10006845_caseD_2;
          case 3:
            goto switchD_10006845_caseD_3;
          }
          goto switchD_10006845_caseD_1;
        }
        break;
      case 3:
        uVar2 = uVar1 & 3;
        *(undefined1 *)param_1 = *(undefined1 *)param_2;
        param_2 = (undefined4 *)((int)param_2 + 1);
        uVar1 = uVar1 >> 2;
        puVar3 = (undefined4 *)((int)param_1 + 1);
        if (7 < uVar1) {
          for (; uVar1 != 0; uVar1 = uVar1 - 1) {
            *puVar3 = *param_2;
            param_2 = param_2 + 1;
            puVar3 = puVar3 + 1;
          }
          switch(uVar2) {
          case 0:
            return param_1;
          case 2:
            goto switchD_10006845_caseD_2;
          case 3:
            goto switchD_10006845_caseD_3;
          }
          goto switchD_10006845_caseD_1;
        }
      }
    }
  }
  switch(uVar1) {
  case 7:
    puVar3[uVar1 - 7] = param_2[uVar1 - 7];
  case 6:
    puVar3[uVar1 - 6] = param_2[uVar1 - 6];
  case 5:
    puVar3[uVar1 - 5] = param_2[uVar1 - 5];
  case 4:
    puVar3[uVar1 - 4] = param_2[uVar1 - 4];
  case 3:
    puVar3[uVar1 - 3] = param_2[uVar1 - 3];
  case 2:
    puVar3[uVar1 - 2] = param_2[uVar1 - 2];
  case 1:
    puVar3[uVar1 - 1] = param_2[uVar1 - 1];
    param_2 = param_2 + uVar1;
    puVar3 = puVar3 + uVar1;
  }
  switch(uVar2) {
  case 1:
switchD_10006845_caseD_1:
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    return param_1;
  case 2:
switchD_10006845_caseD_2:
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    *(undefined1 *)((int)puVar3 + 1) = *(undefined1 *)((int)param_2 + 1);
    return param_1;
  case 3:
switchD_10006845_caseD_3:
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    *(undefined1 *)((int)puVar3 + 1) = *(undefined1 *)((int)param_2 + 1);
    *(undefined1 *)((int)puVar3 + 2) = *(undefined1 *)((int)param_2 + 2);
    return param_1;
  }
switchD_10006845_caseD_0:
  return param_1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006b45 FUN_10006b45
 * Signature and identifiers may be inferred. Body: 10006b45-10006cf1
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_10006b45(int param_1)

{
  BYTE *pBVar1;
  byte *pbVar2;
  byte bVar3;
  byte bVar4;
  UINT CodePage;
  UINT *pUVar5;
  BOOL BVar6;
  uint uVar7;
  uint uVar8;
  BYTE *pBVar9;
  int iVar10;
  byte *pbVar11;
  int iVar12;
  byte *pbVar13;
  undefined4 uVar14;
  undefined4 *puVar15;
  _cpinfo local_1c;
  uint local_8;
  
  FUN_10004a73(0x19);
  CodePage = FUN_10006cf2(param_1);
  if (CodePage != DAT_1000a8e0) {
    if (CodePage != 0) {
      iVar12 = 0;
      pUVar5 = &DAT_10009e08;
LAB_10006b82:
      if (*pUVar5 != CodePage) goto code_r0x10006b86;
      local_8 = 0;
      puVar15 = &DAT_1000aa00;
      for (iVar10 = 0x40; iVar10 != 0; iVar10 = iVar10 + -1) {
        *puVar15 = 0;
        puVar15 = puVar15 + 1;
      }
      iVar12 = iVar12 * 0x30;
      *(undefined1 *)puVar15 = 0;
      pbVar13 = (byte *)(iVar12 + 0x10009e18);
      do {
        bVar3 = *pbVar13;
        pbVar11 = pbVar13;
        while ((bVar3 != 0 && (bVar3 = pbVar11[1], bVar3 != 0))) {
          uVar8 = (uint)*pbVar11;
          if (uVar8 <= bVar3) {
            bVar4 = (&DAT_10009e00)[local_8];
            do {
              pbVar2 = (byte *)((int)&DAT_1000aa00 + uVar8 + 1);
              *pbVar2 = *pbVar2 | bVar4;
              uVar8 = uVar8 + 1;
            } while (uVar8 <= bVar3);
          }
          pbVar11 = pbVar11 + 2;
          bVar3 = *pbVar11;
        }
        local_8 = local_8 + 1;
        pbVar13 = pbVar13 + 8;
      } while (local_8 < 4);
      _DAT_1000a8fc = 1;
      DAT_1000a8e0 = CodePage;
      DAT_1000ab04 = FUN_10006d3c(CodePage);
      DAT_1000a8f0 = *(undefined4 *)(iVar12 + 0x10009e0c);
      DAT_1000a8f4 = *(undefined4 *)(iVar12 + 0x10009e10);
      DAT_1000a8f8 = *(undefined4 *)(iVar12 + 0x10009e14);
      goto LAB_10006cd6;
    }
    goto LAB_10006cd1;
  }
  goto LAB_10006b6c;
code_r0x10006b86:
  pUVar5 = pUVar5 + 0xc;
  iVar12 = iVar12 + 1;
  if (0x10009ef7 < (int)pUVar5) goto code_r0x10006b91;
  goto LAB_10006b82;
code_r0x10006b91:
  BVar6 = GetCPInfo(CodePage,&local_1c);
  uVar8 = 1;
  if (BVar6 == 1) {
    DAT_1000ab04 = 0;
    puVar15 = &DAT_1000aa00;
    for (iVar12 = 0x40; iVar12 != 0; iVar12 = iVar12 + -1) {
      *puVar15 = 0;
      puVar15 = puVar15 + 1;
    }
    *(undefined1 *)puVar15 = 0;
    if (local_1c.MaxCharSize < 2) {
      _DAT_1000a8fc = 0;
      DAT_1000a8e0 = CodePage;
    }
    else {
      DAT_1000a8e0 = CodePage;
      if (local_1c.LeadByte[0] != '\0') {
        pBVar9 = local_1c.LeadByte + 1;
        do {
          bVar3 = *pBVar9;
          if (bVar3 == 0) break;
          for (uVar7 = (uint)pBVar9[-1]; uVar7 <= bVar3; uVar7 = uVar7 + 1) {
            pbVar13 = (byte *)((int)&DAT_1000aa00 + uVar7 + 1);
            *pbVar13 = *pbVar13 | 4;
          }
          pBVar1 = pBVar9 + 1;
          pBVar9 = pBVar9 + 2;
        } while (*pBVar1 != 0);
      }
      do {
        pbVar13 = (byte *)((int)&DAT_1000aa00 + uVar8 + 1);
        *pbVar13 = *pbVar13 | 8;
        uVar8 = uVar8 + 1;
      } while (uVar8 < 0xff);
      DAT_1000ab04 = FUN_10006d3c(CodePage);
      _DAT_1000a8fc = 1;
    }
    DAT_1000a8f0 = 0;
    DAT_1000a8f4 = 0;
    DAT_1000a8f8 = 0;
  }
  else {
    if (DAT_1000a764 == 0) {
      uVar14 = 0xffffffff;
      goto LAB_10006ce3;
    }
LAB_10006cd1:
    FUN_10006d6f();
  }
LAB_10006cd6:
  FUN_10006d98();
LAB_10006b6c:
  uVar14 = 0;
LAB_10006ce3:
  FUN_10004ad4(0x19);
  return uVar14;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006cf2 FUN_10006cf2
 * Signature and identifiers may be inferred. Body: 10006cf2-10006d3b
 * Decompiler message: 
 */

int __cdecl FUN_10006cf2(int param_1)

{
  int iVar1;
  bool bVar2;
  
  if (param_1 == -2) {
    DAT_1000a764 = 1;
                    /* WARNING: Could not recover jumptable at 0x10006d0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetOEMCP();
    return iVar1;
  }
  if (param_1 == -3) {
    DAT_1000a764 = 1;
                    /* WARNING: Could not recover jumptable at 0x10006d21. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = GetACP();
    return iVar1;
  }
  bVar2 = param_1 == -4;
  if (bVar2) {
    param_1 = DAT_1000a78c;
  }
  DAT_1000a764 = (uint)bVar2;
  return param_1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006d3c FUN_10006d3c
 * Signature and identifiers may be inferred. Body: 10006d3c-10006d6e
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10006d3c(int param_1)

{
  if (param_1 == 0x3a4) {
    return 0x411;
  }
  if (param_1 == 0x3a8) {
    return 0x804;
  }
  if (param_1 == 0x3b5) {
    return 0x412;
  }
  if (param_1 != 0x3b6) {
    return 0;
  }
  return 0x404;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006d6f FUN_10006d6f
 * Signature and identifiers may be inferred. Body: 10006d6f-10006d97
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10006d6f(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_1000aa00;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  DAT_1000a8e0 = 0;
  _DAT_1000a8fc = 0;
  DAT_1000ab04 = 0;
  DAT_1000a8f0 = 0;
  DAT_1000a8f4 = 0;
  DAT_1000a8f8 = 0;
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006d98 FUN_10006d98
 * Signature and identifiers may be inferred. Body: 10006d98-10006f1c
 * Decompiler message: 
 */

void FUN_10006d98(void)

{
  byte *pbVar1;
  BOOL BVar2;
  uint uVar3;
  char cVar4;
  uint uVar5;
  uint uVar6;
  ushort *puVar7;
  undefined1 uVar8;
  BYTE *pBVar9;
  CHAR *pCVar10;
  WORD local_518 [256];
  WCHAR local_318 [128];
  WCHAR local_218 [128];
  CHAR local_118 [256];
  _cpinfo local_18;
  
  BVar2 = GetCPInfo(DAT_1000a8e0,&local_18);
  if (BVar2 == 1) {
    uVar3 = 0;
    do {
      local_118[uVar3] = (CHAR)uVar3;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x100);
    local_118[0] = ' ';
    if (local_18.LeadByte[0] != 0) {
      pBVar9 = local_18.LeadByte + 1;
      do {
        uVar3 = (uint)local_18.LeadByte[0];
        if (uVar3 <= *pBVar9) {
          uVar5 = (*pBVar9 - uVar3) + 1;
          uVar6 = uVar5 >> 2;
          pCVar10 = local_118 + uVar3;
          while (uVar6 != 0) {
            uVar6 = uVar6 - 1;
            builtin_memcpy(pCVar10,"    ",4);
            pCVar10 = pCVar10 + 4;
          }
          for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
            *pCVar10 = ' ';
            pCVar10 = pCVar10 + 1;
          }
        }
        local_18.LeadByte[0] = pBVar9[1];
        pBVar9 = pBVar9 + 2;
      } while (local_18.LeadByte[0] != 0);
    }
    FUN_100073ad(1,local_118,0x100,local_518,DAT_1000a8e0,DAT_1000ab04,0);
    FUN_1000715e(DAT_1000ab04,0x100,local_118,0x100,local_218,0x100,DAT_1000a8e0,0);
    FUN_1000715e(DAT_1000ab04,0x200,local_118,0x100,local_318,0x100,DAT_1000a8e0,0);
    uVar3 = 0;
    puVar7 = local_518;
    do {
      if ((*puVar7 & 1) == 0) {
        if ((*puVar7 & 2) != 0) {
          pbVar1 = (byte *)((int)&DAT_1000aa00 + uVar3 + 1);
          *pbVar1 = *pbVar1 | 0x20;
          uVar8 = *(undefined1 *)((int)local_318 + uVar3);
          goto LAB_10006ea4;
        }
        (&DAT_1000a900)[uVar3] = 0;
      }
      else {
        pbVar1 = (byte *)((int)&DAT_1000aa00 + uVar3 + 1);
        *pbVar1 = *pbVar1 | 0x10;
        uVar8 = *(undefined1 *)((int)local_218 + uVar3);
LAB_10006ea4:
        (&DAT_1000a900)[uVar3] = uVar8;
      }
      uVar3 = uVar3 + 1;
      puVar7 = puVar7 + 1;
    } while (uVar3 < 0x100);
  }
  else {
    uVar3 = 0;
    do {
      if ((uVar3 < 0x41) || (0x5a < uVar3)) {
        if ((0x60 < uVar3) && (uVar3 < 0x7b)) {
          pbVar1 = (byte *)((int)&DAT_1000aa00 + uVar3 + 1);
          *pbVar1 = *pbVar1 | 0x20;
          cVar4 = (char)uVar3 + -0x20;
          goto LAB_10006eee;
        }
        (&DAT_1000a900)[uVar3] = 0;
      }
      else {
        pbVar1 = (byte *)((int)&DAT_1000aa00 + uVar3 + 1);
        *pbVar1 = *pbVar1 | 0x10;
        cVar4 = (char)uVar3 + ' ';
LAB_10006eee:
        (&DAT_1000a900)[uVar3] = cVar4;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x100);
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006f1d FUN_10006f1d
 * Signature and identifiers may be inferred. Body: 10006f1d-10006f38
 * Decompiler message: 
 */

void FUN_10006f1d(void)

{
  if (DAT_1000ac44 == 0) {
    FUN_10006b45(-3);
    DAT_1000ac44 = 1;
  }
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006f39 FUN_10006f39
 * Signature and identifiers may be inferred. Body: 10006f39-10006fb7
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10006f39(uint param_1)

{
  int *piVar1;
  DWORD *pDVar2;
  int iVar3;
  DWORD nStdHandle;
  
  if (param_1 < DAT_1000ac20) {
    iVar3 = (param_1 & 0x1f) * 0x24;
    piVar1 = (int *)((&DAT_1000ab20)[(int)param_1 >> 5] + iVar3);
    if (((*(byte *)(piVar1 + 1) & 1) != 0) && (*piVar1 != -1)) {
      if (DAT_1000a57c == 1) {
        if (param_1 == 0) {
          nStdHandle = 0xfffffff6;
        }
        else if (param_1 == 1) {
          nStdHandle = 0xfffffff5;
        }
        else {
          if (param_1 != 2) goto LAB_10006f95;
          nStdHandle = 0xfffffff4;
        }
        SetStdHandle(nStdHandle,(HANDLE)0x0);
      }
LAB_10006f95:
      *(undefined4 *)((&DAT_1000ab20)[(int)param_1 >> 5] + iVar3) = 0xffffffff;
      return 0;
    }
  }
  pDVar2 = FUN_1000617e();
  *pDVar2 = 9;
  pDVar2 = FUN_10006187();
  *pDVar2 = 0;
  return 0xffffffff;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006fb8 FUN_10006fb8
 * Signature and identifiers may be inferred. Body: 10006fb8-10006ff9
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10006fb8(uint param_1)

{
  DWORD *pDVar1;
  
  if ((param_1 < DAT_1000ac20) &&
     ((*(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    return *(undefined4 *)((&DAT_1000ab20)[(int)param_1 >> 5] + (param_1 & 0x1f) * 0x24);
  }
  pDVar1 = FUN_1000617e();
  *pDVar1 = 9;
  pDVar1 = FUN_10006187();
  *pDVar1 = 0;
  return 0xffffffff;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006ffa FUN_10006ffa
 * Signature and identifiers may be inferred. Body: 10006ffa-10007058
 * Decompiler message: 
 */

void __cdecl FUN_10006ffa(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = (param_1 & 0x1f) * 0x24;
  iVar1 = (&DAT_1000ab20)[(int)param_1 >> 5] + iVar2;
  if (*(int *)(iVar1 + 8) == 0) {
    FUN_10004a73(0x11);
    if (*(int *)(iVar1 + 8) == 0) {
      InitializeCriticalSection((LPCRITICAL_SECTION)(iVar1 + 0xc));
      *(int *)(iVar1 + 8) = *(int *)(iVar1 + 8) + 1;
    }
    FUN_10004ad4(0x11);
  }
  EnterCriticalSection((LPCRITICAL_SECTION)((&DAT_1000ab20)[(int)param_1 >> 5] + 0xc + iVar2));
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007059 FUN_10007059
 * Signature and identifiers may be inferred. Body: 10007059-1000707a
 * Decompiler message: 
 */

void __cdecl FUN_10007059(uint param_1)

{
  LeaveCriticalSection
            ((LPCRITICAL_SECTION)
             ((&DAT_1000ab20)[(int)param_1 >> 5] + 0xc + (param_1 & 0x1f) * 0x24));
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007080 _memset
 * Signature and identifiers may be inferred. Body: 10007080-100070d7
 * Decompiler message: 
 */

/* Library Function - Single Match
    _memset
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release */

void * __cdecl _memset(void *_Dst,int _Val,size_t _Size)

{
  uint uVar1;
  uint uVar2;
  size_t sVar3;
  uint *puVar4;
  
  if (_Size == 0) {
    return _Dst;
  }
  uVar1 = _Val & 0xff;
  puVar4 = _Dst;
  if (3 < _Size) {
    uVar2 = -(int)_Dst & 3;
    sVar3 = _Size;
    if (uVar2 != 0) {
      sVar3 = _Size - uVar2;
      do {
        *(undefined1 *)puVar4 = (undefined1)_Val;
        puVar4 = (uint *)((int)puVar4 + 1);
        uVar2 = uVar2 - 1;
      } while (uVar2 != 0);
    }
    uVar1 = uVar1 * 0x1010101;
    _Size = sVar3 & 3;
    uVar2 = sVar3 >> 2;
    if (uVar2 != 0) {
      for (; uVar2 != 0; uVar2 = uVar2 - 1) {
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      }
      if (_Size == 0) {
        return _Dst;
      }
    }
  }
  do {
    *(char *)puVar4 = (char)uVar1;
    puVar4 = (uint *)((int)puVar4 + 1);
    _Size = _Size - 1;
  } while (_Size != 0);
  return _Dst;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100070d8 FUN_100070d8
 * Signature and identifiers may be inferred. Body: 100070d8-10007108
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100070d8(FILE *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  if ((param_1->_flag & 0x40) == 0) {
    FUN_100037bd((uint)param_1);
    uVar1 = __fclose_lk(param_1);
    FUN_1000380f((uint)param_1);
  }
  else {
    param_1->_flag = 0;
  }
  return uVar1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007109 __fclose_lk
 * Signature and identifiers may be inferred. Body: 10007109-10007154
 * Decompiler message: 
 */

/* Library Function - Single Match
    __fclose_lk
   
   Library: Visual Studio 2003 Release */

undefined4 __cdecl __fclose_lk(FILE *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0xffffffff;
  if ((param_1->_flag & 0x83) != 0) {
    uVar2 = FUN_1000350d((int *)param_1);
    __freebuf(param_1);
    iVar1 = FUN_100074f6(param_1->_file);
    if (iVar1 < 0) {
      uVar2 = 0xffffffff;
    }
    else if (param_1->_tmpfname != (char *)0x0) {
      FUN_100067bc(param_1->_tmpfname);
      param_1->_tmpfname = (char *)0x0;
    }
  }
  param_1->_flag = 0;
  return uVar2;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007155 __fptrap
 * Signature and identifiers may be inferred. Body: 10007155-1000715d
 * Decompiler message: 
 */

/* Library Function - Single Match
    __fptrap
   
   Library: Visual Studio 2003 Release */

void __cdecl __fptrap(void)

{
  __amsg_exit(2);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000715e FUN_1000715e
 * Signature and identifiers may be inferred. Body: 1000715e-1000726d;10007281-10007321;10007334-10007381
 * Decompiler message: 
 */

int __cdecl
FUN_1000715e(LCID param_1,uint param_2,char *param_3,int param_4,LPWSTR param_5,int param_6,
            UINT param_7,int param_8)

{
  int iVar1;
  int iVar2;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_100087d0;
  pcStack_10 = seh_entry_10007824;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  if (DAT_1000a794 == 0) {
    ExceptionList = &local_14;
    iVar1 = LCMapStringW(0,0x100,L"",1,(LPWSTR)0x0,0);
    if (iVar1 == 0) {
      iVar1 = LCMapStringA(0,0x100,"",1,(LPSTR)0x0,0);
      if (iVar1 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      DAT_1000a794 = 2;
    }
    else {
      DAT_1000a794 = 1;
    }
  }
  if (0 < param_4) {
    param_4 = FUN_10007382(param_3,param_4);
  }
  if (DAT_1000a794 == 2) {
    iVar1 = LCMapStringA(param_1,param_2,param_3,param_4,(LPSTR)param_5,param_6);
    ExceptionList = local_14;
    return iVar1;
  }
  if (DAT_1000a794 == 1) {
    if (param_7 == 0) {
      param_7 = DAT_1000a78c;
    }
    iVar1 = MultiByteToWideChar(param_7,(-(uint)(param_8 != 0) & 8) + 1,param_3,param_4,(LPWSTR)0x0,
                                0);
    if (iVar1 != 0) {
      local_8 = 0;
      FUN_10007900();
      local_8 = 0xffffffff;
      if ((&stack0x00000000 != (undefined1 *)0x3c) &&
         (iVar2 = MultiByteToWideChar(param_7,1,param_3,param_4,(LPWSTR)&stack0xffffffc4,iVar1),
         iVar2 != 0)) {
        iVar2 = LCMapStringW(param_1,param_2,(LPCWSTR)&stack0xffffffc4,iVar1,(LPWSTR)0x0,0);
        if (iVar2 != 0) {
          if ((param_2 & 0x400) == 0) {
            local_8 = 1;
            FUN_10007900();
            local_8 = 0xffffffff;
            if (&stack0x00000000 == (undefined1 *)0x3c) {
              ExceptionList = local_14;
              return 0;
            }
            iVar1 = LCMapStringW(param_1,param_2,(LPCWSTR)&stack0xffffffc4,iVar1,
                                 (LPWSTR)&stack0xffffffc4,iVar2);
            if (iVar1 == 0) {
              ExceptionList = local_14;
              return 0;
            }
            if (param_6 == 0) {
              param_6 = 0;
              param_5 = (LPWSTR)0x0;
            }
            iVar2 = WideCharToMultiByte(param_7,0x220,(LPCWSTR)&stack0xffffffc4,iVar2,(LPSTR)param_5
                                        ,param_6,(LPCSTR)0x0,(LPBOOL)0x0);
            iVar1 = iVar2;
          }
          else {
            if (param_6 == 0) {
              ExceptionList = local_14;
              return iVar2;
            }
            if (param_6 < iVar2) {
              ExceptionList = local_14;
              return 0;
            }
            iVar1 = LCMapStringW(param_1,param_2,(LPCWSTR)&stack0xffffffc4,iVar1,param_5,param_6);
          }
          if (iVar1 != 0) {
            ExceptionList = local_14;
            return iVar2;
          }
        }
      }
    }
  }
  ExceptionList = local_14;
  return 0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000726e seh_entry_1000726e
 * Signature and identifiers may be inferred. Body: 1000726e-10007271
 * Decompiler message: 
 */

undefined4 seh_entry_1000726e(void)

{
  return 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007322 seh_entry_10007322
 * Signature and identifiers may be inferred. Body: 10007322-10007325
 * Decompiler message: 
 */

undefined4 seh_entry_10007322(void)

{
  return 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007382 FUN_10007382
 * Signature and identifiers may be inferred. Body: 10007382-100073ac
 * Decompiler message: 
 */

int __cdecl FUN_10007382(char *param_1,int param_2)

{
  char *pcVar1;
  int iVar2;
  
  iVar2 = param_2;
  for (pcVar1 = param_1; (iVar2 != 0 && (iVar2 = iVar2 + -1, *pcVar1 != '\0')); pcVar1 = pcVar1 + 1)
  {
  }
  if (*pcVar1 != '\0') {
    return param_2;
  }
  return (int)pcVar1 - (int)param_1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100073ad FUN_100073ad
 * Signature and identifiers may be inferred. Body: 100073ad-100074a5;100074b1-100074f5
 * Decompiler message: 
 */

BOOL __cdecl
FUN_100073ad(DWORD param_1,LPCSTR param_2,int param_3,LPWORD param_4,UINT param_5,LCID param_6,
            int param_7)

{
  undefined1 *puVar1;
  BOOL BVar2;
  int iVar3;
  WORD local_20 [2];
  undefined1 *local_1c;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_100087e8;
  pcStack_10 = seh_entry_10007824;
  local_14 = ExceptionList;
  local_1c = &stack0xffffffc8;
  iVar3 = DAT_1000a798;
  ExceptionList = &local_14;
  puVar1 = &stack0xffffffc8;
  if (DAT_1000a798 == 0) {
    ExceptionList = &local_14;
    BVar2 = GetStringTypeW(1,L"",1,local_20);
    iVar3 = 1;
    puVar1 = local_1c;
    if (BVar2 == 0) {
      BVar2 = GetStringTypeA(0,1,"",1,local_20);
      if (BVar2 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      iVar3 = 2;
      puVar1 = local_1c;
    }
  }
  local_1c = puVar1;
  DAT_1000a798 = iVar3;
  if (DAT_1000a798 != 2) {
    if (DAT_1000a798 == 1) {
      if (param_5 == 0) {
        param_5 = DAT_1000a78c;
      }
      iVar3 = MultiByteToWideChar(param_5,(-(uint)(param_7 != 0) & 8) + 1,param_2,param_3,
                                  (LPWSTR)0x0,0);
      if (iVar3 != 0) {
        local_8 = 0;
        FUN_10007900();
        local_1c = &stack0xffffffc8;
        _memset(&stack0xffffffc8,0,iVar3 * 2);
        local_8 = 0xffffffff;
        if ((&stack0x00000000 != (undefined1 *)0x38) &&
           (iVar3 = MultiByteToWideChar(param_5,1,param_2,param_3,(LPWSTR)&stack0xffffffc8,iVar3),
           iVar3 != 0)) {
          BVar2 = GetStringTypeW(param_1,(LPCWSTR)&stack0xffffffc8,iVar3,param_4);
          ExceptionList = local_14;
          return BVar2;
        }
      }
    }
    ExceptionList = local_14;
    return 0;
  }
  if (param_6 == 0) {
    param_6 = DAT_1000a77c;
  }
  BVar2 = GetStringTypeA(param_6,param_1,param_2,param_3,param_4);
  ExceptionList = local_14;
  return BVar2;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100074a6 seh_entry_100074a6
 * Signature and identifiers may be inferred. Body: 100074a6-100074a9
 * Decompiler message: 
 */

undefined4 seh_entry_100074a6(void)

{
  return 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100074f6 FUN_100074f6
 * Signature and identifiers may be inferred. Body: 100074f6-10007552
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100074f6(uint param_1)

{
  undefined4 uVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_1000ac20) &&
     ((*(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_10006ffa(param_1);
    uVar1 = FUN_10007553(param_1);
    FUN_10007059(param_1);
    return uVar1;
  }
  pDVar2 = FUN_1000617e();
  *pDVar2 = 9;
  pDVar2 = FUN_10006187();
  *pDVar2 = 0;
  return 0xffffffff;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007553 FUN_10007553
 * Signature and identifiers may be inferred. Body: 10007553-100075d5
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10007553(uint param_1)

{
  int iVar1;
  int iVar2;
  HANDLE hObject;
  BOOL BVar3;
  DWORD DVar4;
  undefined4 uVar5;
  
  iVar1 = FUN_10006fb8(param_1);
  if (iVar1 != -1) {
    if ((param_1 == 1) || (param_1 == 2)) {
      iVar1 = FUN_10006fb8(2);
      iVar2 = FUN_10006fb8(1);
      if (iVar2 == iVar1) goto LAB_100075a1;
    }
    hObject = (HANDLE)FUN_10006fb8(param_1);
    BVar3 = CloseHandle(hObject);
    if (BVar3 == 0) {
      DVar4 = GetLastError();
      goto LAB_100075a3;
    }
  }
LAB_100075a1:
  DVar4 = 0;
LAB_100075a3:
  FUN_10006f39(param_1);
  *(undefined1 *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) = 0;
  if (DVar4 == 0) {
    uVar5 = 0;
  }
  else {
    FUN_1000610b(DVar4);
    uVar5 = 0xffffffff;
  }
  return uVar5;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100075e0 gap_routine_100075e0
 * Signature and identifiers may be inferred. Body: 100075e0-10007622;10007624-10007629;1000762c-10007663
 * Decompiler message: 
 */

int gap_routine_100075e0(byte *param_1,byte *param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  byte bVar3;
  byte bVar4;
  bool bVar5;
  
  if (((uint)param_1 & 3) != 0) {
    if (((uint)param_1 & 1) != 0) {
      bVar4 = *param_1;
      param_1 = param_1 + 1;
      bVar5 = bVar4 < *param_2;
      if (bVar4 != *param_2) goto LAB_10007624;
      param_2 = param_2 + 1;
      if (bVar4 == 0) {
        return 0;
      }
      if (((uint)param_1 & 2) == 0) goto LAB_100075f0;
    }
    uVar1 = *(undefined2 *)param_1;
    param_1 = param_1 + 2;
    bVar4 = (byte)uVar1;
    bVar5 = bVar4 < *param_2;
    if (bVar4 != *param_2) goto LAB_10007624;
    if (bVar4 == 0) {
      return 0;
    }
    bVar4 = (byte)((ushort)uVar1 >> 8);
    bVar5 = bVar4 < param_2[1];
    if (bVar4 != param_2[1]) goto LAB_10007624;
    if (bVar4 == 0) {
      return 0;
    }
    param_2 = param_2 + 2;
  }
LAB_100075f0:
  while( true ) {
    uVar2 = *(undefined4 *)param_1;
    bVar4 = (byte)uVar2;
    bVar5 = bVar4 < *param_2;
    if (bVar4 != *param_2) break;
    if (bVar4 == 0) {
      return 0;
    }
    bVar4 = (byte)((uint)uVar2 >> 8);
    bVar5 = bVar4 < param_2[1];
    if (bVar4 != param_2[1]) break;
    if (bVar4 == 0) {
      return 0;
    }
    bVar4 = (byte)((uint)uVar2 >> 0x10);
    bVar5 = bVar4 < param_2[2];
    if (bVar4 != param_2[2]) break;
    bVar3 = (byte)((uint)uVar2 >> 0x18);
    if (bVar4 == 0) {
      return 0;
    }
    bVar5 = bVar3 < param_2[3];
    if (bVar3 != param_2[3]) break;
    param_2 = param_2 + 4;
    param_1 = param_1 + 4;
    if (bVar3 == 0) {
      return 0;
    }
  }
LAB_10007624:
  return (uint)bVar5 * -2 + 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007670 FUN_10007670
 * Signature and identifiers may be inferred. Body: 10007670-100076ad
 * Decompiler message: 
 */

int __cdecl FUN_10007670(byte *param_1,byte *param_2)

{
  byte bVar1;
  int iVar2;
  byte abStack_28 [32];
  
  abStack_28[0x1c] = 0;
  abStack_28[0x1d] = 0;
  abStack_28[0x1e] = 0;
  abStack_28[0x1f] = 0;
  abStack_28[0x18] = 0;
  abStack_28[0x19] = 0;
  abStack_28[0x1a] = 0;
  abStack_28[0x1b] = 0;
  abStack_28[0x14] = 0;
  abStack_28[0x15] = 0;
  abStack_28[0x16] = 0;
  abStack_28[0x17] = 0;
  abStack_28[0x10] = 0;
  abStack_28[0x11] = 0;
  abStack_28[0x12] = 0;
  abStack_28[0x13] = 0;
  abStack_28[0xc] = 0;
  abStack_28[0xd] = 0;
  abStack_28[0xe] = 0;
  abStack_28[0xf] = 0;
  abStack_28[8] = 0;
  abStack_28[9] = 0;
  abStack_28[10] = 0;
  abStack_28[0xb] = 0;
  abStack_28[4] = 0;
  abStack_28[5] = 0;
  abStack_28[6] = 0;
  abStack_28[7] = 0;
  abStack_28[0] = 0;
  abStack_28[1] = 0;
  abStack_28[2] = 0;
  abStack_28[3] = 0;
  while( true ) {
    bVar1 = *param_2;
    if (bVar1 == 0) break;
    param_2 = param_2 + 1;
    abStack_28[(int)(uint)bVar1 >> 3] = abStack_28[(int)(uint)bVar1 >> 3] | '\x01' << (bVar1 & 7);
  }
  iVar2 = -1;
  do {
    iVar2 = iVar2 + 1;
    bVar1 = *param_1;
    if (bVar1 == 0) {
      return iVar2;
    }
    param_1 = param_1 + 1;
  } while ((abStack_28[(int)(uint)bVar1 >> 3] >> (bVar1 & 7) & 1) == 0);
  return iVar2;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100076b0 _strncmp
 * Signature and identifiers may be inferred. Body: 100076b0-100076e7
 * Decompiler message: 
 */

/* Library Function - Single Match
    _strncmp
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release */

int __cdecl _strncmp(char *_Str1,char *_Str2,size_t _MaxCount)

{
  char cVar1;
  char cVar2;
  size_t sVar3;
  int iVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  
  uVar5 = 0;
  sVar3 = _MaxCount;
  pcVar6 = _Str1;
  if (_MaxCount != 0) {
    do {
      if (sVar3 == 0) break;
      sVar3 = sVar3 - 1;
      cVar1 = *pcVar6;
      pcVar6 = pcVar6 + 1;
    } while (cVar1 != '\0');
    iVar4 = _MaxCount - sVar3;
    do {
      pcVar6 = _Str2;
      pcVar7 = _Str1;
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      pcVar7 = _Str1 + 1;
      pcVar6 = _Str2 + 1;
      cVar2 = *_Str1;
      cVar1 = *_Str2;
      _Str2 = pcVar6;
      _Str1 = pcVar7;
    } while (cVar1 == cVar2);
    uVar5 = 0;
    if ((byte)pcVar6[-1] <= (byte)pcVar7[-1]) {
      if (pcVar6[-1] == pcVar7[-1]) {
        return 0;
      }
      uVar5 = 0xfffffffe;
    }
    uVar5 = ~uVar5;
  }
  return uVar5;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100076f0 FUN_100076f0
 * Signature and identifiers may be inferred. Body: 100076f0-10007729
 * Decompiler message: 
 */

byte * __cdecl FUN_100076f0(byte *param_1,byte *param_2)

{
  byte bVar1;
  byte *pbVar2;
  byte abStack_28 [32];
  
  abStack_28[0x1c] = 0;
  abStack_28[0x1d] = 0;
  abStack_28[0x1e] = 0;
  abStack_28[0x1f] = 0;
  abStack_28[0x18] = 0;
  abStack_28[0x19] = 0;
  abStack_28[0x1a] = 0;
  abStack_28[0x1b] = 0;
  abStack_28[0x14] = 0;
  abStack_28[0x15] = 0;
  abStack_28[0x16] = 0;
  abStack_28[0x17] = 0;
  abStack_28[0x10] = 0;
  abStack_28[0x11] = 0;
  abStack_28[0x12] = 0;
  abStack_28[0x13] = 0;
  abStack_28[0xc] = 0;
  abStack_28[0xd] = 0;
  abStack_28[0xe] = 0;
  abStack_28[0xf] = 0;
  abStack_28[8] = 0;
  abStack_28[9] = 0;
  abStack_28[10] = 0;
  abStack_28[0xb] = 0;
  abStack_28[4] = 0;
  abStack_28[5] = 0;
  abStack_28[6] = 0;
  abStack_28[7] = 0;
  abStack_28[0] = 0;
  abStack_28[1] = 0;
  abStack_28[2] = 0;
  abStack_28[3] = 0;
  while( true ) {
    bVar1 = *param_2;
    if (bVar1 == 0) break;
    param_2 = param_2 + 1;
    abStack_28[(int)(uint)bVar1 >> 3] = abStack_28[(int)(uint)bVar1 >> 3] | '\x01' << (bVar1 & 7);
  }
  do {
    pbVar2 = param_1;
    bVar1 = *pbVar2;
    if (bVar1 == 0) {
      return (byte *)0x0;
    }
    param_1 = pbVar2 + 1;
  } while ((abStack_28[(int)(uint)bVar1 >> 3] >> (bVar1 & 7) & 1) == 0);
  return pbVar2;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000772c __global_unwind2
 * Signature and identifiers may be inferred. Body: 1000772c-1000774b
 * Decompiler message: 
 */

/* Library Function - Single Match
    __global_unwind2
   
   Library: Visual Studio */

void __cdecl __global_unwind2(PVOID param_1)

{
  RtlUnwind(param_1,(PVOID)0x10007744,(PEXCEPTION_RECORD)0x0,(PVOID)0x0);
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000774c seh_entry_1000774c
 * Signature and identifiers may be inferred. Body: 1000774c-1000776d
 * Decompiler message: 
 */

undefined4 seh_entry_1000774c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  
  uVar1 = 1;
  if ((*(uint *)(param_1 + 4) & 6) != 0) {
    *param_4 = param_2;
    uVar1 = 3;
  }
  return uVar1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 1000776e __local_unwind2
 * Signature and identifiers may be inferred. Body: 1000776e-100077d5
 * Decompiler message: 
 */

/* Library Function - Single Match
    __local_unwind2
   
   Libraries: Visual Studio 1998 Debug, Visual Studio 1998 Release, Visual Studio 2003 Debug, Visual
   Studio 2003 Release */

void __cdecl __local_unwind2(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  void *pvStack_1c;
  code *pcStack_18;
  undefined4 local_14;
  int iStack_10;
  
  iStack_10 = param_1;
  pcStack_18 = seh_entry_1000774c;
  pvStack_1c = ExceptionList;
  ExceptionList = &pvStack_1c;
  while( true ) {
    iVar1 = *(int *)(param_1 + 8);
    iVar2 = *(int *)(param_1 + 0xc);
    if ((iVar2 == -1) || (iVar2 == param_2)) break;
    local_14 = *(undefined4 *)(iVar1 + iVar2 * 0xc);
    *(undefined4 *)(param_1 + 0xc) = local_14;
    if (*(int *)(iVar1 + 4 + iVar2 * 0xc) == 0) {
      FUN_10007802();
      (**(code **)(iVar1 + 8 + iVar2 * 0xc))();
    }
  }
  ExceptionList = pvStack_1c;
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100077f9 gap_routine_100077f9
 * Signature and identifiers may be inferred. Body: 100077f9-10007801
 * Decompiler message: 
 */

void __fastcall gap_routine_100077f9(undefined4 param_1)

{
  undefined4 in_EAX;
  undefined4 unaff_EBP;
  
  DAT_1000a028 = param_1;
  DAT_1000a024 = in_EAX;
  DAT_1000a02c = unaff_EBP;
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007802 FUN_10007802
 * Signature and identifiers may be inferred. Body: 10007802-10007819
 * Decompiler message: 
 */

void FUN_10007802(void)

{
  undefined4 in_EAX;
  int unaff_EBP;
  
  DAT_1000a028 = *(undefined4 *)(unaff_EBP + 8);
  DAT_1000a024 = in_EAX;
  DAT_1000a02c = unaff_EBP;
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007824 seh_entry_10007824
 * Signature and identifiers may be inferred. Body: 10007824-100078e0
 * Decompiler message: 
 */

undefined4 seh_entry_10007824(int param_1,PVOID param_2,undefined4 param_3)

{
  int iVar1;
  int extraout_ECX;
  undefined1 *puVar2;
  int iVar3;
  undefined1 *puVar4;
  int iStack_c;
  undefined4 uStack_8;
  
  puVar4 = &stack0xfffffffc;
  puVar2 = &stack0xfffffffc;
  if ((*(uint *)(param_1 + 4) & 6) == 0) {
    iStack_c = param_1;
    uStack_8 = param_3;
    *(int **)((int)param_2 + -4) = &iStack_c;
    iVar1 = *(int *)((int)param_2 + 8);
    for (iVar3 = *(int *)((int)param_2 + 0xc); iVar3 != -1; iVar3 = *(int *)(iVar1 + iVar3 * 0xc)) {
      if (*(int *)(iVar1 + 4 + iVar3 * 0xc) != 0) {
        iVar1 = (**(code **)(iVar1 + 4 + iVar3 * 0xc))(puVar2,iVar3,puVar4);
        param_2 = *(PVOID *)(puVar2 + 0xc);
        if (iVar1 != 0) {
          if (iVar1 < 0) {
            return 0;
          }
          iVar1 = *(int *)((int)param_2 + 8);
          __global_unwind2(param_2);
          puVar2 = (undefined1 *)((int)param_2 + 0x10);
          __local_unwind2((int)param_2,iVar3);
          FUN_10007802();
          *(undefined4 *)((int)param_2 + 0xc) = *(undefined4 *)(iVar1 + extraout_ECX * 4);
          (**(code **)(iVar1 + 8 + extraout_ECX * 4))();
        }
      }
      iVar1 = *(int *)((int)param_2 + 8);
    }
  }
  else {
    __local_unwind2((int)param_2,-1);
  }
  return 1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100078e1 FUN_100078e1
 * Signature and identifiers may be inferred. Body: 100078e1-100078fb
 * Decompiler message: 
 */

void FUN_100078e1(int param_1)

{
  __local_unwind2(*(int *)(param_1 + 0x18),*(int *)(param_1 + 0x1c));
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007900 FUN_10007900
 * Signature and identifiers may be inferred. Body: 10007900-1000792e
 * Decompiler message: 
 */

/* WARNING: Unable to track spacebase fully for stack */

void FUN_10007900(void)

{
  uint in_EAX;
  undefined1 *puVar1;
  undefined4 unaff_retaddr;
  
  puVar1 = &stack0x00000004;
  for (; 0xfff < in_EAX; in_EAX = in_EAX - 0x1000) {
    puVar1 = puVar1 + -0x1000;
  }
  *(undefined4 *)(puVar1 + (-4 - in_EAX)) = unaff_retaddr;
  return;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007930 FUN_10007930
 * Signature and identifiers may be inferred. Body: 10007930-100079ff
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint __thiscall FUN_10007930(void *this,byte *param_1,byte *param_2)

{
  bool bVar1;
  int iVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  char cVar6;
  void *extraout_ECX;
  void *this_00;
  void *extraout_ECX_00;
  uint uVar8;
  uint uVar9;
  uint uVar7;
  
  iVar2 = _DAT_1000a8dc;
  if (DAT_1000a77c == 0) {
    bVar5 = 0xff;
    do {
      do {
        cVar6 = '\0';
        if (bVar5 == 0) goto LAB_1000797e;
        bVar5 = *param_2;
        param_2 = param_2 + 1;
        bVar4 = *param_1;
        param_1 = param_1 + 1;
      } while (bVar4 == bVar5);
      bVar3 = bVar5 + 0xbf + (-((byte)(bVar5 + 0xbf) < 0x1a) & 0x20U) + 0x41;
      bVar4 = bVar4 + 0xbf;
      bVar5 = bVar4 + (-(bVar4 < 0x1a) & 0x20U) + 0x41;
    } while (bVar5 == bVar3);
    cVar6 = (bVar5 < bVar3) * -2 + '\x01';
LAB_1000797e:
    uVar7 = (uint)cVar6;
  }
  else {
    LOCK();
    _DAT_1000a8dc = _DAT_1000a8dc + 1;
    UNLOCK();
    bVar1 = 0 < DAT_1000a8d8;
    if (bVar1) {
      LOCK();
      UNLOCK();
      _DAT_1000a8dc = iVar2;
      FUN_10004a73(0x13);
      this = extraout_ECX;
    }
    uVar9 = (uint)bVar1;
    uVar7 = 0xff;
    uVar8 = 0;
    do {
      do {
        if ((char)uVar7 == '\0') goto LAB_100079df;
        bVar5 = *param_2;
        uVar7 = CONCAT31((int3)(uVar7 >> 8),bVar5);
        param_2 = param_2 + 1;
        bVar4 = *param_1;
        uVar8 = CONCAT31((int3)(uVar8 >> 8),bVar4);
        param_1 = param_1 + 1;
      } while (bVar5 == bVar4);
      uVar8 = FUN_10007b76(this,uVar8);
      uVar7 = FUN_10007b76(this_00,uVar7);
      this = extraout_ECX_00;
    } while ((byte)uVar8 == (byte)uVar7);
    uVar8 = (uint)((byte)uVar8 < (byte)uVar7);
    uVar7 = (1 - uVar8) - (uint)(uVar8 != 0);
LAB_100079df:
    if (uVar9 == 0) {
      LOCK();
      _DAT_1000a8dc = _DAT_1000a8dc + -1;
      UNLOCK();
    }
    else {
      FUN_10004ad4(0x13);
    }
  }
  return uVar7;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007a00 FUN_10007a00
 * Signature and identifiers may be inferred. Body: 10007a00-10007b00
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_10007a00(byte *param_1,char *param_2,void *param_3)

{
  char cVar1;
  int iVar2;
  byte bVar3;
  ushort uVar4;
  uint uVar5;
  undefined4 uVar6;
  void *this;
  uint uVar7;
  bool bVar8;
  uint uVar9;
  
  iVar2 = _DAT_1000a8dc;
  uVar6 = 0;
  if (param_3 != (void *)0x0) {
    if (DAT_1000a77c == 0) {
      do {
        bVar3 = *param_1;
        cVar1 = *param_2;
        uVar4 = CONCAT11(bVar3,cVar1);
        if (bVar3 == 0) break;
        uVar4 = CONCAT11(bVar3,cVar1);
        uVar7 = (uint)uVar4;
        if (cVar1 == '\0') break;
        param_1 = param_1 + 1;
        param_2 = param_2 + 1;
        if ((0x40 < bVar3) && (bVar3 < 0x5b)) {
          uVar7 = (uint)CONCAT11(bVar3 + 0x20,cVar1);
        }
        uVar4 = (ushort)uVar7;
        bVar3 = (byte)uVar7;
        if ((0x40 < bVar3) && (bVar3 < 0x5b)) {
          uVar4 = (ushort)CONCAT31((int3)(uVar7 >> 8),bVar3 + 0x20);
        }
        bVar3 = (byte)(uVar4 >> 8);
        bVar8 = bVar3 < (byte)uVar4;
        if (bVar3 != (byte)uVar4) goto LAB_10007a5f;
        param_3 = (void *)((int)param_3 + -1);
      } while (param_3 != (void *)0x0);
      uVar6 = 0;
      bVar3 = (byte)(uVar4 >> 8);
      bVar8 = bVar3 < (byte)uVar4;
      if (bVar3 != (byte)uVar4) {
LAB_10007a5f:
        uVar6 = 0xffffffff;
        if (!bVar8) {
          uVar6 = 1;
        }
      }
    }
    else {
      LOCK();
      _DAT_1000a8dc = _DAT_1000a8dc + 1;
      UNLOCK();
      bVar8 = 0 < DAT_1000a8d8;
      if (bVar8) {
        LOCK();
        UNLOCK();
        _DAT_1000a8dc = iVar2;
        FUN_10004a73(0x13);
      }
      uVar9 = (uint)bVar8;
      uVar5 = 0;
      uVar7 = 0;
      do {
        uVar5 = CONCAT31((int3)(uVar5 >> 8),*param_1);
        uVar7 = CONCAT31((int3)(uVar7 >> 8),*param_2);
        if ((uVar5 == 0) || (uVar7 == 0)) break;
        param_1 = param_1 + 1;
        param_2 = param_2 + 1;
        uVar7 = FUN_10007b76(param_3,uVar7);
        uVar5 = FUN_10007b76(this,uVar5);
        bVar8 = uVar5 < uVar7;
        if (uVar5 != uVar7) goto LAB_10007ad5;
        param_3 = (void *)((int)param_3 + -1);
      } while (param_3 != (void *)0x0);
      uVar6 = 0;
      bVar8 = uVar5 < uVar7;
      if (uVar5 != uVar7) {
LAB_10007ad5:
        uVar6 = 0xffffffff;
        if (!bVar8) {
          uVar6 = 1;
        }
      }
      if (uVar9 == 0) {
        LOCK();
        _DAT_1000a8dc = _DAT_1000a8dc + -1;
        UNLOCK();
      }
      else {
        FUN_10004ad4(0x13);
      }
    }
  }
  return uVar6;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007b01 FUN_10007b01
 * Signature and identifiers may be inferred. Body: 10007b01-10007b75
 * Decompiler message: 
 */

uint __thiscall FUN_10007b01(void *this,int param_1,uint param_2)

{
  BOOL BVar1;
  int iVar2;
  undefined4 local_8;
  
  if (param_1 + 1U < 0x101) {
    param_1._2_2_ = *(ushort *)(PTR_DAT_10009be8 + param_1 * 2);
  }
  else {
    if ((PTR_DAT_10009be8[(param_1 >> 8 & 0xffU) * 2 + 1] & 0x80) == 0) {
      local_8 = CONCAT31((int3)((uint)this >> 8),(char)param_1) & 0xffff00ff;
      iVar2 = 1;
    }
    else {
      local_8._0_2_ = CONCAT11((char)param_1,(char)((uint)param_1 >> 8));
      local_8 = CONCAT22((short)((uint)this >> 0x10),(undefined2)local_8) & 0xff00ffff;
      iVar2 = 2;
    }
    BVar1 = FUN_100073ad(1,(LPCSTR)&local_8,iVar2,(LPWORD)((int)&param_1 + 2),0,0,1);
    if (BVar1 == 0) {
      return 0;
    }
  }
  return param_1._2_2_ & param_2;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007b76 FUN_10007b76
 * Signature and identifiers may be inferred. Body: 10007b76-10007c40
 * Decompiler message: 
 */

uint __thiscall FUN_10007b76(void *this,uint param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  void *local_8;
  
  uVar1 = param_1;
  if (DAT_1000a77c == 0) {
    if ((0x40 < (int)param_1) && ((int)param_1 < 0x5b)) {
      uVar1 = param_1 + 0x20;
    }
  }
  else {
    iVar3 = 1;
    local_8 = this;
    if ((int)param_1 < 0x100) {
      if (DAT_1000a00c < 2) {
        uVar2 = (byte)PTR_DAT_10009be8[param_1 * 2] & 1;
      }
      else {
        uVar2 = FUN_10007b01(this,param_1,1);
      }
      if (uVar2 == 0) {
        return uVar1;
      }
    }
    if ((PTR_DAT_10009be8[((int)uVar1 >> 8 & 0xffU) * 2 + 1] & 0x80) == 0) {
      param_1 = CONCAT31((int3)(param_1 >> 8),(char)uVar1) & 0xffff00ff;
    }
    else {
      uVar2 = param_1 >> 0x10;
      param_1._0_2_ = CONCAT11((char)uVar1,(char)(uVar1 >> 8));
      param_1 = CONCAT22((short)uVar2,(undefined2)param_1) & 0xff00ffff;
      iVar3 = 2;
    }
    iVar3 = FUN_1000715e(DAT_1000a77c,0x100,(char *)&param_1,iVar3,(LPWSTR)&local_8,3,0,1);
    if (iVar3 != 0) {
      if (iVar3 == 1) {
        uVar1 = (uint)local_8 & 0xff;
      }
      else {
        uVar1 = (uint)local_8 & 0xffff;
      }
    }
  }
  return uVar1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007c50 gap_routine_10007c50
 * Signature and identifiers may be inferred. Body: 10007c50-10007c83
 * Decompiler message: 
 */

longlong gap_routine_10007c50(uint param_1,int param_2,uint param_3,int param_4)

{
  if (param_4 == 0 && param_2 == 0) {
    return (ulonglong)param_1 * (ulonglong)param_3;
  }
  return CONCAT44((int)((ulonglong)param_1 * (ulonglong)param_3 >> 0x20) +
                  param_2 * param_3 + param_1 * param_4,
                  (int)((ulonglong)param_1 * (ulonglong)param_3));
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007c90 gap_routine_10007c90
 * Signature and identifiers may be inferred. Body: 10007c90-10007c94
 * Decompiler message: 
 */

int __fastcall gap_routine_10007c90(undefined4 param_1,int param_2)

{
  return param_2 + -1;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007d18 gap_routine_10007d18
 * Signature and identifiers may be inferred. Body: 10007cd6-10007d5b
 * Decompiler message: 
 */

uint * __fastcall gap_routine_10007d18(undefined4 param_1,uint *param_2)

{
  uint uVar1;
  char cVar2;
  uint uVar3;
  char cVar4;
  uint unaff_EBX;
  
  while( true ) {
    uVar1 = param_2[-1];
    cVar4 = (char)unaff_EBX;
    if ((char)uVar1 == cVar4) {
      return param_2 + -1;
    }
    if ((char)uVar1 == '\0') {
      return (uint *)0x0;
    }
    cVar2 = (char)(uVar1 >> 8);
    if (cVar2 == cVar4) {
      return (uint *)((int)param_2 + -3);
    }
    if (cVar2 == '\0') {
      return (uint *)0x0;
    }
    cVar2 = (char)(uVar1 >> 0x10);
    if (cVar2 == cVar4) {
      return (uint *)((int)param_2 + -2);
    }
    if (cVar2 == '\0') {
      return (uint *)0x0;
    }
    cVar2 = (char)(uVar1 >> 0x18);
    if (cVar2 == cVar4) {
      return (uint *)((int)param_2 + -1);
    }
    if (cVar2 == '\0') break;
    while( true ) {
      uVar1 = *param_2;
      uVar3 = uVar1 ^ 0xffffffff ^ uVar1 + 0x7efefeff;
      param_2 = param_2 + 1;
      if (((uVar1 ^ unaff_EBX ^ 0xffffffff ^ (uVar1 ^ unaff_EBX) + 0x7efefeff) & 0x81010100) != 0)
      break;
      if ((uVar3 & 0x81010100) != 0) {
        if ((uVar3 & 0x1010100) != 0) {
          return (uint *)0x0;
        }
        if ((uVar1 + 0x7efefeff & 0x80000000) == 0) {
          return (uint *)0x0;
        }
      }
    }
  }
  return (uint *)0x0;
}


/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007d5c KERNEL32.DLL::RtlUnwind
 * Signature and identifiers may be inferred. Body: 10007d5c-10007d61
 * Decompiler message: 
 */

void RtlUnwind(PVOID TargetFrame,PVOID TargetIp,PEXCEPTION_RECORD ExceptionRecord,PVOID ReturnValue)

{
                    /* WARNING: Could not recover jumptable at 0x10007d5c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  RtlUnwind(TargetFrame,TargetIp,ExceptionRecord,ReturnValue);
  return;
}


