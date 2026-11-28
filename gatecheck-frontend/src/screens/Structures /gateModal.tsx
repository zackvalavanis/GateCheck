import type { GateModalType } from "../../types/types"

export function GateModal({ show, onClose, gates }: GateModalType) {

  if (!show) {
    return;
  }

  const flights = gates?.flights.map((g) => (
    g
  ))

  const format_time = (minutes: number): string => {
    const hours = Math.floor(minutes / 60);
    const mins = minutes % 60;
    return `${String(hours).padStart(2, '0')}:${String(mins).padStart(2, '0')}`
  }

  return (
    <>
      <p>Hello</p>
      <p>{gates?.gate_id}</p>
      {flights?.map((fli) => (
        <div>
          <p>{fli.airport}</p>
          <p>{fli.flight}</p>
          <p>{format_time(fli.low)}</p>
          <p>{format_time(fli.high)}</p>
        </div >
      ))
      }

      <button onClick={onClose}>Close</button>
    </>
  )
}