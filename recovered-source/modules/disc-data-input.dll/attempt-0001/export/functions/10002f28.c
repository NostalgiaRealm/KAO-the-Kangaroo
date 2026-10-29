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

