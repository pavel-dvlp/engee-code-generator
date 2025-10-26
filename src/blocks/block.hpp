#pragma once
#include <json-c/json.h>
#include <memory>

class Block {
protected:
    int id_;
    const char* type_;
public:
    Block(int id, const char* type) : 
        id_(id), 
        type_(type) {}
    int id() { return id_; };
    const char* type() { return type_; };
    void printInfo();
    virtual void check() = 0;
    virtual void addInput(const char* portName, int blockId, int portId) = 0;
};

std::unique_ptr<Block> parseBlock(json_object* json, int i);

class Clock: public Block 
{
public:
    Clock(int id);
    void check() override;
    void addInput(const char* portName, int blockId, int portId) override;
};

class Constant: public Block 
{
public:
    Constant(int id);
    void check() override;
    void addInput(const char* portName, int blockId, int portId) override;
};

class Terminator: public Block 
{
public:
    Terminator(int id);
    void check() override;
    void addInput(const char* portName, int blockId, int portId) override;
};

class Integrator: public Block 
{
public:
    Integrator(int id);
    void check() override;
    void addInput(const char* portName, int blockId, int portId) override;
};

class Trigonometry: public Block 
{
public:
    Trigonometry(int id);
    void check() override;
    void addInput(const char* portName, int blockId, int portId) override;
};

class Gain: public Block 
{
public:
    Gain(int id);
    void check() override;
    void addInput(const char* portName, int blockId, int portId) override;
};

class Sum: public Block 
{
public:
    Sum(int id);
    void check() override;
    void addInput(const char* portName, int blockId, int portId) override;
};

class Product: public Block 
{
public:
    Product(int id);
    void check() override;
    void addInput(const char* portName, int blockId, int portId) override;
};

class Mux: public Block 
{
public:
    Mux(int id);
    void check() override;
    void addInput(const char* portName, int blockId, int portId) override;
};

class Demux: public Block 
{
public:
    Demux(int id);
    void check() override;
    void addInput(const char* portName, int blockId, int portId) override;
};