#pragma once

struct Identify final : Service::AccessoryInformation {
private:
    Characteristic::Identify *identify;

public:
    Identify();
    bool update() override;
};
