#include "EagleApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "ModulesApp.h"
#include "MooseSyntax.h"

InputParameters
EagleApp::validParams()
{
  InputParameters params = MooseApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

EagleApp::EagleApp(const InputParameters & parameters) : MooseApp(parameters)
{
  EagleApp::registerAll(_factory, _action_factory, _syntax);
}

EagleApp::~EagleApp() {}

void
EagleApp::registerAll(Factory & f, ActionFactory & af, Syntax & syntax)
{
  ModulesApp::registerAllObjects<EagleApp>(f, af, syntax);
  Registry::registerObjectsTo(f, {"EagleApp"});
  Registry::registerActionsTo(af, {"EagleApp"});

  /* register custom execute flags, action syntax, etc. here */
}

void
EagleApp::registerApps()
{
  registerApp(EagleApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
extern "C" void
EagleApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  EagleApp::registerAll(f, af, s);
}
extern "C" void
EagleApp__registerApps()
{
  EagleApp::registerApps();
}
