#include <iostream>
using namespace std;
class Device
{
public:
  virtual void turnOn() = 0;
  virtual void turnOff() = 0;
  virtual ~Device() {}
};

class Light : public Device
{
public:
  void turnOn()
  {
    cout << "Light is ON\n";
  }
  void turnOff()
  {
    cout << "Light is OFF\n";
  }
};

class MusicPlayer : public Device
{
public:
  void turnOn()
  {
    cout << "Music Player is ON\n";
  }
  void turnOff()
  {
    cout << "Music Player is OFF\n";
  }
};

class AirConditioner : public Device
{
public:
  void turnOn()
  {
    cout << "Air Conditioner is ON\n";
  }
  void turnOff()
  {
    cout << "Air Conditioner is OFF\n";
  }
};

class Command
{
public:
  virtual void execute() = 0;
  virtual void undo() = 0;
  virtual ~Command() {}
};

class TurnOnCommand : public Command
{
  Device *device;

public:
  TurnOnCommand(Device *dev)
  {
    device = dev;
  }
  void execute()
  {
    device->turnOn();
  }
  void undo()
  {
    device->turnOff();
  }
};

class TurnOffCommand : public Command
{
  Device *device;

public:
  TurnOffCommand(Device *dev)
  {
    device = dev;
  }
  void execute()
  {
    device->turnOff();
  }
  void undo()
  {
    device->turnOn();
  }
};

class SmartHomeRemote
{
  Command *history[100];
  int historyCount;

public:
  SmartHomeRemote()
  {
    historyCount = 0;
  }
  void executeCommand(Command *cmd)
  {
    cmd->execute();
    if (historyCount < 100)
    {
      history[historyCount] = cmd;
      historyCount++;
    }
  }
  void undoLastCommand()
  {
    if (historyCount > 0)
    {
      historyCount--;
      history[historyCount]->undo();
    }
  }
};

int main()
{
  Light light;
  MusicPlayer music;
  AirConditioner ac;
  TurnOnCommand lightOn(&light);
  TurnOffCommand lightOff(&light);
  TurnOnCommand musicOn(&music);
  TurnOffCommand musicOff(&music);
  TurnOnCommand acOn(&ac);
  TurnOffCommand acOff(&ac);
  SmartHomeRemote remote;
  remote.executeCommand(&lightOn);
  remote.executeCommand(&musicOn);
  remote.executeCommand(&acOn);
  remote.undoLastCommand();
  remote.undoLastCommand();
  remote.executeCommand(&lightOff);
}
