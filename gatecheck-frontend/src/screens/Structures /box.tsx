import Box from '@mui/material/Box';
import { type Gate } from '../../types/types';
import { useState, useEffect } from 'react';
import "./box.css"
import { GateModal } from './gateModal';

export default function BoxBasic() {
  const [gates, setGates] = useState<Gate[]>([])
  // const [loading, setLoading] = useState(false)
  const [gateModalShowing, setIsGateModalShowing] = useState<string | null>(null)

  useEffect(() => {
    const get_gates = async () => {
      // setLoading(true);
      try {
        const res = await fetch('/api/state')
        if (!res.ok) {
          console.log("No response");
          return;
        }
        const data = await res.json()
        setGates(data);
      } catch (error) {
        console.log(error);
      }
    }
    get_gates();

    const id = setInterval(async () => {
      try {
        const res2 = await fetch("/api/next", {
          "method": "POST"
        })
        if (!res2.ok) {
          console.log("No response")
          return;
        } else {
          get_gates();
        }
        const data = await res2.json();
        if (data.done) {
          clearInterval(id);
          return;
        }
      } catch (error) {
        console.log(error)
      }
    }, 1)
    return () => clearInterval(id);
  }, [])


  const handleOpenGateModal = (gate: Gate) => {
    setIsGateModalShowing(gate.gate_id)
  }


  const gateMatch = gates.find((g) => (
    g.gate_id === gateModalShowing
  )) ?? null

  return (
    <div className='box-entire-page'>
      <div className='box-page'>
        {gates.filter((gate) => gate.flights.length > 0).sort((a, b) => a.gate_id.localeCompare(b.gate_id, undefined, { numeric: true })).map((gate) => (
          <div key={gate.gate_id}>
            <Box className='boxes' onClick={() => handleOpenGateModal(gate)} component="section" sx={{ p: 3, border: '1px dashed grey', cursor: 'pointer' }}>
              <p>{gate.gate_id}</p>
            </Box>
          </div>
        ))}
        <GateModal gates={gateMatch} show={gateModalShowing != null} onClose={() => setIsGateModalShowing(null)}></GateModal>
      </div >
    </div>
  );
}