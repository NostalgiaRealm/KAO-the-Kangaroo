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

