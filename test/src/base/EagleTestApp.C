//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html
#include "EagleTestApp.h"
#include "EagleApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "MooseSyntax.h"

InputParameters
EagleTestApp::validParams()
{
  InputParameters params = EagleApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

EagleTestApp::EagleTestApp(const InputParameters & parameters) : MooseApp(parameters)
{
  EagleTestApp::registerAll(
      _factory, _action_factory, _syntax, getParam<bool>("allow_test_objects"));
}

EagleTestApp::~EagleTestApp() {}

void
EagleTestApp::registerAll(Factory & f, ActionFactory & af, Syntax & s, bool use_test_objs)
{
  EagleApp::registerAll(f, af, s);
  if (use_test_objs)
  {
    Registry::registerObjectsTo(f, {"EagleTestApp"});
    Registry::registerActionsTo(af, {"EagleTestApp"});
  }
}

void
EagleTestApp::registerApps()
{
  registerApp(EagleApp);
  registerApp(EagleTestApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
// External entry point for dynamic application loading
extern "C" void
EagleTestApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  EagleTestApp::registerAll(f, af, s);
}
extern "C" void
EagleTestApp__registerApps()
{
  EagleTestApp::registerApps();
}
