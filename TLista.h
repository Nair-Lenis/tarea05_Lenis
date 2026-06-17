// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// Nodo de la estructura de datos
template <typename T>
class TNode
{
public:
    T Data;
    TNode<T>* Next;

    TNode(const T& InData)
    {
        Data = InData;
        Next = nullptr;
    }
};

// Contenedor de Lista Enlazada basado en Plantillas (Templates)
template <typename T>
class TLista
{
private:
    TNode<T>* Head;
    int32 Size;

public:
    TLista()
    {
        Head = nullptr;
        Size = 0;
    }

    ~TLista()
    {
        Vaciar();
    }

    // Insertar elemento al final de la lista
    void Insertar(const T& InData)
    {
        TNode<T>* NuevoNodo = new TNode<T>(InData);

        if (!Head)
        {
            Head = NuevoNodo;
        }
        else
        {
            TNode<T>* Temp = Head;
            while (Temp->Next)
            {
                Temp = Temp->Next;
            }
            Temp->Next = NuevoNodo;
        }
        Size++;
    }

    // Obtener un elemento por su índice (retorna falso si está fuera de rango)
    bool Obtener(int32 Index, T& OutData) const
    {
        if (Index < 0 || Index >= Size || !Head)
        {
            return false;
        }

        TNode<T>* Temp = Head;
        for (int32 i = 0; i < Index; ++i)
        {
            Temp = Temp->Next;
        }

        OutData = Temp->Data;
        return true;
    }

    // Retorna la cantidad de elementos en la lista
    int32 GetSize() const
    {
        return Size;
    }

    // Libera la memoria dinámica utilizada por los nodos
    void Vaciar()
    {
        TNode<T>* Temp = Head;
        while (Temp)
        {
            TNode<T>* NextNode = Temp->Next;
            delete Temp;
            Temp = NextNode;
        }
        Head = nullptr;
        Size = 0;
    }
};
